---
name: contract-todo
description: >-
  Maintains the Humanity contract to-do list in contracts/TODO.md. Use when
  working on contracts in this repository (ra.*, flex.token, fractal.perm,
  ra.claim, ra.authex, ra.org, ra.pure, ra.fees, ra.resources), when the user
  asks what is left to complete, a contract to-do, or a sweeping audit, and
  whenever a contract task is requested, narrowed, cancelled, or finished.
  Read the list before that work and update it in the same turn.
---

# Contract to-do

`contracts/TODO.md` is the only contract task list. Update that file. Do not start a second list in the chat, in `PLAN.md`, or in a comment.

Mainnet gates stay in `TO-DO-B4-MAINNET.md`. Contributor requests stay in `docs/contributing/requests.md`. Node `TODO` comments under `libraries/` are not rows here unless the user asks to track node work.

## When to edit the list

Do this in the same turn as the work, before the final reply.

1. **Before contract work**, read `contracts/TODO.md` (Open, Later, Gated, Already shipped).
2. **User requests a contract task** that is not already a row: add it under Open, then do the work. If it duplicates Already shipped, say so and do not add a row.
3. **Task finished in the tree** (code or docs match the "Done when" cell, even if uncommitted): remove it from Open. Add one line under Already shipped naming the files. Do not mark done from a plan or a comment.
4. **Part of a row finished**: narrow the row to what is still open. Do not leave the finished half in the task cell.
5. **User cancels or defers**: move the row to Later, or delete it if they rejected the work. Say which ID changed.
6. **Audit shows a row is already true**: move it to Already shipped and name the evidence.
7. **Gated row**: if the user asks to implement it, check the write-up column. If that write-up is not in the repo, stop and add or point at the missing request. Do not add tables or actions ahead of it.

## Row rules

- Next ID is one higher than the highest `C-` number anywhere in the file. Never reuse an ID.
- Open columns: ID, Task, Where, Done when. One task per row. Done when is a check a later session can run.
- Later is not the current queue. Do not pull a Later row into the session unless the user names it.
- Gated rows stay gated until the named write-up exists.
- Already shipped is a short bullet, not a second open list. Keep it to facts an agent might otherwise re-file.
- Leave `TO-DO-B4-MAINNET.md` and `docs/contributing/requests.md` alone unless the user asked to change those lists.

## Boundaries

- Social recovery and deposit proofs: no new tables until the Gated write-up exists (`PLAN.md`).
- Do not compile `external/Eden`. Board helpers that ship are `contracts/fractal.perm`.
- Do not edit submodule commits.
- Do not commit this file unless the user asks.
