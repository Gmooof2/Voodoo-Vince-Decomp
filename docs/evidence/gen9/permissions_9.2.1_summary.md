# Unmatched Bash/PowerShell commands, 9.1 and 9.2.1 (T14.c1)

totals: commands 3310; unmatched 3310; result text denied/Permission 69; files 2053
unmatched per column: 9.1 matching 649; 9.1 tooling 469; 9.2.1 2192

## shape x column (a command can carry several shapes)
| shape | 9.1 matching | 9.1 tooling | 9.2.1 |
|---|---|---|---|
| leading_cd | 640 | 461 | 2141 |
| pipe | 484 | 351 | 1512 |
| git_read | 31 | 45 | 214 |
| git_other | 3 | 3 | 9 |
| py_heredoc | 18 | 15 | 110 |
| py_c | 14 | 8 | 41 |
| py_other_script | 148 | 61 | 343 |
| write_outside_repo | 2 | 18 | 59 |
| redirect | 76 | 73 | 395 |
| read_only_unix | 322 | 214 | 1003 |
| other | 0 | 3 | 11 |

## top leading tokens per shape
- leading_cd: `grep` 569, `sed` 430, `C:/Users/<you>/AppData/Local/Programs/Py` 316, `PY=C:/Users/<you>/AppData/Local/Programs` 292, `cat` 282, `bash` 179, `for` 120, `git diff` 114
- pipe: `grep` 545, `sed` 256, `PY=C:/Users/<you>/AppData/Local/Programs` 208, `cat` 177, `C:/Users/<you>/AppData/Local/Programs/Py` 158, `bash` 94, `git diff` 92, `for` 91
- git_read: `git diff` 114, `git show` 62, `git grep` 39, `git log` 38, `git ls-files` 16, `git status` 15, `git rev-parse` 3, `git -C ../../../.. show` 1
- git_other: `git reset` 5, `git add` 2, `git -C eB fetch` 2, `git mv` 1, `git check-ignore` 1, `git read-tree` 1, `git --version` 1, `git checkout` 1
- py_heredoc: `C:/Users/<you>/AppData/Local/Programs/Py` 78, `PY=C:/Users/<you>/AppData/Local/Programs` 53, `P=C:/Users/<you>/AppData/Local/Programs/` 5, `"C:/Users/<you>/AppData/Local/Programs/P` 3, `PY="C:/Users/<you>/AppData/Local/Program` 3, `python` 1
- py_c: `PY=C:/Users/<you>/AppData/Local/Programs` 26, `C:/Users/<you>/AppData/Local/Programs/Py` 19, `P=C:/Users/<you>/AppData/Local/Programs/` 13, `PY="C:/Users/<you>/AppData/Local/Program` 5
- py_other_script: `C:/Users/<you>/AppData/Local/Programs/Py` 220, `PY=C:/Users/<you>/AppData/Local/Programs` 213, `P=C:/Users/<you>/AppData/Local/Programs/` 93, `PY="C:/Users/<you>/AppData/Local/Program` 21, `"C:/Users/<you>/AppData/Local/Programs/P` 3, `P="C:/Users/<you>/AppData/Local/Programs` 2
- write_outside_repo: `cat` 39, `PY=C:/Users/<you>/AppData/Local/Programs` 16, `C:/Users/<you>/AppData/Local/Programs/Py` 9, `mkdir` 2, `rm` 2, `(codex` 1, `P=C:/Users/<you>/AppData/Local/Programs/` 1, `tail` 1
- redirect: `cat` 192, `PY=C:/Users/<you>/AppData/Local/Programs` 81, `mkdir` 44, `C:/Users/<you>/AppData/Local/Programs/Py` 40, `P=C:/Users/<you>/AppData/Local/Programs/` 20, `awk` 19, `bash` 14, `grep` 13
- read_only_unix: `grep` 570, `sed` 392, `cat` 301, `ls` 102, `wc` 85, `tail` 47, `head` 30, `find` 8
- other: `rm` 3, `sleep` 3, `mkdir` 2, `F="C:/Users/<you>/AppData/Local/Temp/cla` 2, `cut` 1, `echo` 1, `R="J:/Projects/Voodoo` 1, `S="C:/Users/<you>/AppData/Local/Temp/cla` 1
