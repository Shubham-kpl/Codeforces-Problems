#!/usr/bin/env python3
"""Sort Codeforces solutions into rating buckets.

Layout:   <LETTER>/<bucket>/<contest>.cpp        e.g.  B/below-1600/1834.cpp

    python3 organize.py              sort loose files (and retry the `unrated` folders)
    python3 organize.py --dry-run    only show what would move
    python3 organize.py --refresh    re-download the rating list first

File names (the folder letter is the problem index):
    1834.cpp     problem 1834 + folder letter           (B/1834.cpp -> 1834B)
    1967-1.cpp   version 1 (B1) if the problem has versions, else a 2nd copy of B
    670D1.cpp    explicit index                          (-> 670D1)

Ratings come from the Codeforces API. Div2 problems that belong to a Div1 contest
(e.g. 1169C == 1168A) are found through the contest's own problem list. Anything the
script cannot place with certainty is left where it is and reported - it never guesses.
Only the Python standard library is used.
"""
import argparse
import json
import re
import subprocess
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent

# rating < limit  ->  bucket.  Edit here to change the folder structure.
BUCKETS = [("below-1200", 1200), ("below-1600", 1600), ("below-2000", 2000)]
TOP_BUCKET = "2000-and-above"
UNRATED = "unrated"

API = "https://codeforces.com/api/"
CACHE = Path.home() / ".cache" / "codeforces-organize" / "problemset.json"
CACHE_TTL = 6 * 3600     # re-download the rating list after 6 hours
RETRY_AFTER = 30 * 60    # unrated/unknown problems trigger a refresh if the cache is older
NAME_RE = re.compile(r"^(\d+)([A-Z]\d?)?(?:-(\d+))?\.cpp$")


class Unresolved(Exception):
    def __init__(self, msg, retry=False):
        super().__init__(msg)
        self.retry = retry  # True if a fresher rating list might fix it


def bucket_for(rating):
    if rating is None:
        return UNRATED
    for name, limit in BUCKETS:
        if rating < limit:
            return name
    return TOP_BUCKET


# ---------------------------------------------------------------- Codeforces API
_last_call = [0.0]


def api(method, **params):
    wait = 2.1 - (time.time() - _last_call[0])  # API allows 1 request / 2 s
    if wait > 0:
        time.sleep(wait)
    url = API + method + ("?" + urllib.parse.urlencode(params) if params else "")
    req = urllib.request.Request(url, headers={"User-Agent": "cf-organize/1.0"})
    try:
        with urllib.request.urlopen(req, timeout=120) as resp:
            data = json.load(resp)
    except urllib.error.HTTPError as e:
        try:
            data = json.load(e)
        except ValueError:
            raise RuntimeError("HTTP %d from %s" % (e.code, method))
    except (urllib.error.URLError, OSError, ValueError) as e:
        raise RuntimeError("%s: %s" % (method, e))
    finally:
        _last_call[0] = time.time()
    if data.get("status") != "OK":
        raise RuntimeError(data.get("comment", "API error"))
    return data["result"]


def load_problems(force):
    """{contestId(str): {index: [rating|None, name]}} from cache or the API."""
    age = time.time() - CACHE.stat().st_mtime if CACHE.exists() else None
    if force or age is None or age > CACHE_TTL:
        try:
            table = {}
            for p in api("problemset.problems")["problems"]:
                table.setdefault(str(p["contestId"]), {})[p["index"]] = [p.get("rating"), p["name"]]
            CACHE.parent.mkdir(parents=True, exist_ok=True)
            CACHE.write_text(json.dumps(table))
        except RuntimeError as e:
            if age is None:
                raise SystemExit("Could not download the Codeforces problem list: %s" % e)
            print("warning: refresh failed (%s) - using the cached list" % e)
    return json.loads(CACHE.read_text())


def cache_age():
    return time.time() - CACHE.stat().st_mtime if CACHE.exists() else float("inf")


def contest_problems(cid):
    """Problems of one contest straight from its standings (covers Div2-only slots)."""
    try:
        probs = api("contest.standings", contestId=cid)["problems"]
    except RuntimeError as e:
        raise Unresolved("contest %s: not in the problem list and standings lookup failed (%s)" % (cid, e), True)
    return {p["index"]: [p.get("rating"), p["name"]] for p in probs}


# ------------------------------------------------------------------- resolving
def pick(cid, idx_map, base, n):
    for cand in ([base + n] if n else []) + [base]:
        if cand in idx_map:
            return cand, idx_map[cand]
    if base + "1" in idx_map:
        raise Unresolved("%s%s has several versions (%s1, %s2, ...) - rename it %s-1.cpp / %s-2.cpp"
                         % (cid, base, base, base, cid, cid))
    return None


def resolve(letter, name, problems, extra):
    m = NAME_RE.match(name)
    if not m:
        raise Unresolved("file name not recognised (expected <contest>.cpp)")
    cid, explicit, n = m.group(1), m.group(2), m.group(3)
    base = explicit or letter
    hit = pick(cid, problems.get(cid, {}), base, n)
    if hit is None:
        if cid not in extra:
            extra[cid] = contest_problems(cid)
        hit = pick(cid, extra[cid], base, n)
    if hit is None:
        raise Unresolved("contest %s has no problem %s" % (cid, base), True)
    index, (rating, pname) = hit
    return rating, "%s%s %s" % (cid, index, pname)


# ------------------------------------------------------------------- file work
def collect():
    items = []
    for d in sorted(ROOT.iterdir()):
        if d.is_dir() and re.fullmatch(r"[A-Z]", d.name):
            items += [(d.name, p) for p in sorted(d.glob("*.cpp"))]
            items += [(d.name, p) for p in sorted((d / UNRATED).glob("*.cpp"))]
    return items


def make_plan(items, problems):
    extra, plan = {}, []
    for letter, path in items:
        try:
            rating, label = resolve(letter, path.name, problems, extra)
            plan.append((path, ROOT / letter / bucket_for(rating) / path.name, label, rating, None))
        except Unresolved as e:
            plan.append((path, None, None, None, e))
    return plan


def is_tracked(path):
    try:
        return subprocess.run(["git", "-C", str(ROOT), "ls-files", "--error-unmatch", str(path)],
                              capture_output=True).returncode == 0
    except OSError:
        return False


def move(src, dst):
    dst.parent.mkdir(exist_ok=True)
    if is_tracked(src):
        subprocess.run(["git", "-C", str(ROOT), "mv", str(src), str(dst)], check=True)
    else:
        src.rename(dst)


def main():
    ap = argparse.ArgumentParser(description="Sort Codeforces solutions into rating folders.")
    ap.add_argument("--dry-run", action="store_true", help="show what would move, change nothing")
    ap.add_argument("--refresh", action="store_true", help="re-download the rating list first")
    args = ap.parse_args()

    items = collect()
    if not items:
        print("Nothing to sort.")
        return
    problems = load_problems(args.refresh)
    plan = make_plan(items, problems)

    stale = any((r is None and err is None) or (err is not None and err.retry) for _, _, _, r, err in plan)
    if stale and not args.refresh and cache_age() > RETRY_AFTER:
        problems = load_problems(True)  # maybe the rating was published meanwhile
        plan = make_plan(items, problems)

    moved = left = 0
    for path, dest, label, rating, err in plan:
        rel = path.relative_to(ROOT)
        if err is not None:
            print("  ?  %s: %s" % (rel, err))
            left += 1
        elif dest.parent == path.parent:
            print("  -  %s: still unrated (%s)" % (rel, label))
            left += 1
        elif dest.exists():
            print("  !  %s: %s already exists, not overwriting" % (rel, dest.relative_to(ROOT)))
            left += 1
        else:
            print("  %s -> %s   [%s, %s]" % (rel, dest.relative_to(ROOT), label, rating or UNRATED))
            if not args.dry_run:
                move(path, dest)
            moved += 1

    if not args.dry_run:  # tidy up emptied `unrated` folders
        for d in ROOT.glob("[A-Z]/" + UNRATED):
            if d.is_dir() and not any(d.iterdir()):
                d.rmdir()
    print("%s %d file(s)%s." % ("Would move" if args.dry_run else "Moved", moved,
                                ", %d left in place" % left if left else ""))


if __name__ == "__main__":
    main()
