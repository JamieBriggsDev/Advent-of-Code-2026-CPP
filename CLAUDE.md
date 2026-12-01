# CLAUDE.md

## Scope: tooling only, puzzles are the human's

This repo is the human's own Advent of Code attempt. Your work is limited to **tooling**: the C++ harness in `cpp/harness/` (Day registration, Answer, Input, CLI), GitHub workflows, CMake files, and documentation.

Puzzle solving is off-limits, and this is a hard rule. Never write, suggest, hint at, review for correctness, or debug the logic of any Advent of Code solution, even if asked in passing or a task brushes against puzzle code. If a request touches puzzle logic, stop and say it is out of scope. Then offer only the tooling side, such as build, CI, or docs changes.

The shared helper library in `cpp/core/` counts as puzzle code and falls under the same rule. Never write, change, suggest changes to, review, or debug it, even when the human asks directly. Decline and leave `cpp/core/` to the human.

## Agent skills

### Issue tracker

Issues and specs live as GitHub issues on this repo (from `git remote`), via the `gh` CLI. See `docs/agents/issue-tracker.md`.

### Triage labels

Default five-role vocabulary (needs-triage, needs-info, ready-for-agent, ready-for-human, wontfix), applied as GitHub labels. See `docs/agents/triage-labels.md`.

### Domain docs

Single-context: one `GLOSSARY.md` and `docs/adr/` at the repo root. See `docs/agents/domain.md`.
