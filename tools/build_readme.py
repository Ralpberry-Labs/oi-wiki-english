"""Expand {{cses:ID}} tokens in README.template.md into links with official CSES titles.

data/cses_tasks.tsv (id, title, section) was generated from https://cses.fi/problemset/.
Usage: python3 tools/build_readme.py
"""
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parent.parent
titles = {}
for line in (ROOT / "data" / "cses_tasks.tsv").read_text().splitlines():
    task_id, title, _section = line.split("\t")
    titles[task_id] = title


def link(match):
    task_id = match.group(1)
    if task_id not in titles:
        raise SystemExit(f"unknown CSES task {task_id}")
    return f"[{titles[task_id]}](https://cses.fi/problemset/task/{task_id})"


text = re.sub(r"\{\{cses:(\d+)\}\}", link, (ROOT / "README.template.md").read_text())
(ROOT / "README.md").write_text(text)
print("README.md written,", len(re.findall(r"cses.fi/problemset/task/", text)), "CSES links")
