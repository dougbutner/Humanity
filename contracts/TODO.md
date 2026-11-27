# Contract to-do

Living list of unfinished **contract** work. The `contract-todo` skill (`.cursor/skills/contract-todo/SKILL.md`) keeps this file: add a row when contract work is requested, move or narrow a row when that work lands in the tree.

Mainnet release gates stay in [TO-DO-B4-MAINNET.md](../TO-DO-B4-MAINNET.md). Docs and CI requests stay in [docs/contributing/requests.md](../docs/contributing/requests.md). Do not copy those rows here.

Audit date: 2026-11-26.

## Open

| ID | Task | Where | Done when |
| --- | --- | --- | --- |
| C-1 | `ra.claim` / `ra.authex` signature tests are not in the build. The suite (v1 credit/claim, EM and ED `linksig`/`claimsig`, nonce replay, `claimopen`) sits in `unittests/ra.claim_tests.cpp.bak`. `unittests/CMakeLists.txt` globs `*.cpp` only. | `unittests/ra.claim_tests.cpp.bak` | The file is `unittests/ra.claim_tests.cpp`, it links into `unit_test`, and those cases pass. |
| C-2 | `fractal.perm` has no contract tests. Core epoch math is covered by `unittests/permission_epoch_tests.cpp`. The actions that sort a board and send `updateauth` / `setepoch` are not. | `contracts/fractal.perm`, `unittests/` | A unit test pushes `setelection`, `adjthreshold`, and `setdecay` and checks the resulting permission and epoch, including rejection of `owner` and `active`. |
| C-3 | Devnet boot does not finish the contracts it can compile. `fractal.perm` is never created or deployed. `flex.token` is deployed without `--add-code`, so `openpool` / `seedpool` / inline transfers fail (`contracts/ra.pure/PERMISSIONS.md`). `ra.claim` is deployed with code permission but its treasury is not funded, so `claim` / `claimsig` / `claimopen` cannot pay. | `scripts/launch-devnet.py` | A `--reset` boot creates and sets `fractal.perm`, adds code permission on `flex.token`, and either transfers a named RA amount into `ra.claim` or prints the exact transfer the operator must send. A community account that will host a board also needs `fractal.perm@eosio.code` on the parent permission `setelection` uses; the boot documents that link. |
| C-4 | `EM_ED_KEYS`, `ED25519_VERIFY`, and `PERMISSION_EPOCH_DECAY` are activated only inside `scripts/launch-devnet.py`. `genesis/README.md` and `tutorials/bios-boot-tutorial/` never name them. Signed claims and epoch decay stay off on any other boot. | `genesis/README.md` or the bios boot tutorial | That boot path lists the three digests from the README and activates them before `ra.authex`, `ra.claim`, and any election permission are used. |
| C-5 | Nothing we compile runs an election. `external/Eden` is reference source (`set_board_permission` in `elections.cpp`) and is not a CMake target. `fractal.perm` only applies a winner list the caller already has. | `contracts/fractal.perm`, `external/Eden` | A contract in `contracts/` that `scripts/compile-contracts.sh` builds records a round and applies the board through `updateauth` + `setepoch` (itself or via `fractal.perm`). Or this row is closed here with one sentence that elections stay off-chain and `fractal.perm` is only the applier. |
| C-6 | Activity fees do not pay producers and approved work. Pure Liquid says half of transfer, swap, and systemic-pool fees do. `flex.token` sends `project_rate` to whatever `project_account` was configured. `ra.fees` holds RAM, namebid, and powerup fees and only donates onward when REX is available; REX is disabled, so the balance sits. | `contracts/ra.pure/flex.token.cpp`, `contracts/ra.fees` | A configured share of those fees arrives at the producer or work account named in the contract, and the rest stays holder income and vault depth. The share is a parameter or a named constant, not a silent hardcode. |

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

Do not re-open these. Checked against the tree on 2026-11-26.

- `EM_ED_KEYS`, `ED25519_VERIFY`, `PERMISSION_EPOCH_DECAY` in the node, and activated by `scripts/launch-devnet.py`.
- `ra.authex`: `createlink`, `adminlink`, `linksig`, `bridgelink`, `unlink`. `ra.claim`: `addrelayer`, `rmrelayer`, `credit`, `claim`, `creditopen`, `claimsig`, `claimopen`, `cfgclaim`.
- `flex.token` reflection, inheritance, `setswap` / `setexempt`, `openpool` / `seedpool` / `collectpool`. `subliquid`, `transferpos`, and `burn` are intentionally absent.
- `fractal.perm`: `setelection`, `adjthreshold`, `setdecay`.
- Native permission epochs and `unittests/permission_epoch_tests.cpp`.
- `ra.org` role, review, and trickle backpay. `ra.resources` CPU/NET plans funded by a `fund` transfer.
- `scripts/compile-contracts.sh` wasm list matches the shipping `add_subdirectory` entries in `contracts/CMakeLists.txt` (test contracts excluded).
