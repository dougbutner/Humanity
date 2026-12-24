# Contract to-do

Living list of unfinished **contract** work. The `contract-todo` skill (`.cursor/skills/contract-todo/SKILL.md`) keeps this file: add a row when contract work is requested, move or narrow a row when that work lands in the tree.

Mainnet release gates stay in [TO-DO-B4-MAINNET.md](../TO-DO-B4-MAINNET.md). Docs and CI requests stay in [docs/contributing/requests.md](../docs/contributing/requests.md). Do not copy those rows here.

Audit date: 2026-12-24.

## Open

| ID | Task | Where | Done when |
| --- | --- | --- | --- |
| C-1 | `ra.claim` / `ra.authex` signature tests are in `unittests/ra.claim_tests.cpp` and linked into `unit_test`. A chain-opening run still has to pass: genesis writes 65536 TAPOS rows, and the tester was opening a 16MiB state. | `unittests/ra.claim_tests.cpp`, `libraries/testing/include/eosio/testing/tester.hpp` | `unit_test --run_test=ra_claim_tests` exits 0 and the log does not contain `skip:`. |
| C-2 | `fractal.perm` action tests are in `unittests/fractal_perm_tests.cpp` (`setelection`, `adjthreshold`, `setdecay`, `recordround`, owner/active rejection). The same tester genesis path has to stay up for those cases. | `unittests/fractal_perm_tests.cpp`, `libraries/testing/include/eosio/testing/tester.hpp` | `unit_test --run_test=fractal_perm_tests` exits 0 and the log does not contain `skip:`. |

## Later

Not in the current queue. Do not start these unless the user asks. `FUTURE.md` is the longer note for the first row.

| ID | Task | Where | Done when |
| --- | --- | --- | --- |
| C-7 | Non-aborting `try_recover_key`, and a contract-readable permission read, so a bad signature does not fail the transaction and so `claimsig` can see a permission without `get_permission` being host-only. | `libraries/chain` host functions, then `ra.authex` / `ra.claim` | Both intrinsics exist, are feature-gated the same way as `recover_key`, and one claim or link action uses them. v1 `recover_key` keeps working. |

## Gated

Do not add tables or actions for these until the write-up named here is in the repo. [PLAN.md](../PLAN.md) boundaries.

| ID | Write this first | Then |
| --- | --- | --- |
| C-8 | A contribution request with the trust model for deposit proofs (headers, receipts, or state proofs). Relayer `credit` stays until that request exists. | `ra.claim` accepts a proof in place of a trusted relayer for that deposit. See `contracts/ra.claim/FUTURE.md`. |
| C-9 | A contribution request that names the social-recovery account graph and the limit check (Whitepaper §5). | A contract stores that graph and enforces the limit. No table before the request. |
| C-10 | A short action sequence for Pure Liquid twins: which contract records inventory committed on the foreign chain, and what that record allows (`openpool` for the twin). Empty accounts do not list a market (`PURE-LIQUID.md` §7). | That sequence is implemented. `ra.claim` credits and `flex.token` governance `openpool` are not that vote. |

## Already shipped

Do not re-open these. Checked against the tree on 2026-12-24.

- `scripts/launch-devnet.py`: creates and deploys `fractal.perm`, `--add-code` on `flex.token`, transfers `--claim-fund` (default `1000000.0000 RA`) to `ra.claim` with memo `treasury`, and prints the `fractal.perm@ra.code` parent-permission command. Creates `ra.revenue`.
- `genesis/README.md` and `tutorials/bios-boot-tutorial/bios-boot-tutorial.py`: list and activate `EM_ED_KEYS`, `ED25519_VERIFY`, and `PERMISSION_EPOCH_DECAY` on `ra` before `ra.authex`, `ra.claim`, and election permissions. `ED25519_VERIFY` digest is `81947d6c8956a9d4e09b48e6e0b4f354d3e2fcef1e2fc701f261bf7ada408b96` (the builtin spec). Same digest in `scripts/launch-devnet.py` and `README.md`.
- `contracts/fractal.perm`: `recordround` stores a Visual-Identity meeting (`classic`, `infinity`, `fastclub` × `election`, `top3`, `multirole`, `roleelect`, `cream`, `roundtable`, `rtpaid`). Group 0 on an advancing format sends `updateauth` and `setepoch`. `infinity` only runs a roundtable. `unittests/fractal_perm_tests.cpp` covers the record.
- `contracts/ra.pure/flex.token.cpp`: `forge` sets holder rate and work rate to the named 1% constants and `project_account` to `ra.revenue`. Swap `Col` fees forward `work_share` (half) and leave the rest on the contract. `contracts/ra.fees/src/ra.fees.cpp` sends the same half of RAM, namebid, and powerup fees to `ra.revenue`.
- `EM_ED_KEYS`, `ED25519_VERIFY`, `PERMISSION_EPOCH_DECAY` in the node, and activated by `scripts/launch-devnet.py`.
- `ra.authex`: `createlink`, `adminlink`, `linksig`, `bridgelink`, `unlink`. `ra.claim`: `addrelayer`, `rmrelayer`, `credit`, `claim`, `creditopen`, `claimsig`, `claimopen`, `cfgclaim`.
- `flex.token` reflection, inheritance, `setswap` / `setexempt`, `openpool` / `seedpool` / `collectpool`. `subliquid`, `transferpos`, and `burn` are intentionally absent.
- `fractal.perm`: `setelection`, `adjthreshold`, `setdecay`.
- Native permission epochs and `unittests/permission_epoch_tests.cpp`.
- `ra.org` role, review, and trickle backpay. `ra.resources` CPU/NET plans funded by a `fund` transfer.
- `scripts/compile-contracts.sh` wasm list matches the shipping `add_subdirectory` entries in `contracts/CMakeLists.txt` (test contracts excluded).
