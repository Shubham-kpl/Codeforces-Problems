<h1 align="center">Codeforces Problems </h1>

<p >
  Welcome dear friend! 👋<br>
  This repository contains the list of almost all the Codeforces problems that I have solved!
</p>

---

## 📁 Folder Structure

Problems are categorized by their **difficulty rating**.

- The root contains one folder per problem letter: `A`, `B`, `C`, `D`, `E`, `F`, `G`
- Each letter folder is split into rating buckets:

| Folder           | Problem rating                              |
| ---------------- | ------------------------------------------- |
| `below-1200`     | Below 1200                                  |
| `below-1600`     | 1200 – 1599                                 |
| `below-2000`     | 1600 – 1999                                 |
| `2000-and-above` | 2000 and above (created when first needed)  |
| `unrated`        | Rating not published yet                    |

Example path: `A/below-1600/1889.cpp` → problem **1889A**

## 🛠️ organize.py

A Python script (standard library only) that moves new solutions into the right rating folder.

```bash
python3 organize.py             # sort loose files (and retry the unrated folders)
python3 organize.py --dry-run   # only show what would move
python3 organize.py --refresh   # re-download the rating list first
```

## 🌿 Branch Nomenclature

| When                                  | Suggested branch name                        | Example                    |
| ------------------------------------- | -------------------------------------------- | -------------------------- |
| Problems solved **during a contest**  | `contest-<contest_id>-<dd-mm-yyyy>`          | `contest-2218-08-05-2026`  |
| **Regular** problem solving           | `problems-<dd-mm-yyyy>` (today's date)       | `problems-12-12-2026`      |
| Problems solved **during virtual contest**  | `virtual-contest-<contest_id>-<dd-mm-yyyy>`          | `virtual-contest-2294-07-12-2026`  |

---

<p >
  See you soon with some new problems!<br>
  Have a nice day 😀
</p>
