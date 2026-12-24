# Humanity

The human-first blockchain, built on p2p trust, mining attention, and Pure Liquid Finance.

**Humanity** is a C++ implementation of the Humanity protocol by **Tetra Grids**, derived from [Spring](https://github.com/AntelopeIO/spring) 2.0 (the [Antelope](https://github.com/AntelopeIO) protocol) with support for Savanna consensus. It contains blockchain node software, the core system contracts, and supporting tools for developers and node operators.

Humanity is everything Spring 2.0 was meant to be, plus:

- **Signing for many types** — K1, R1, WebAuthn, plus Wire **EM** (EIP-191) and **ED** (ed25519). Link an external key with `ra.authex` (`linksig`) and unlock a credited deposit with `ra.claim` (`claimsig`).
- **A human-first resource model** — Tonomy-style app registry and `loginwithapp` (per-app `user@app` keys). Contracts pay user-row RAM with `payer=get_self()`. Users pay CPU/NET, or rent via `ra.resources` / powerup. Block producers produce blocks.
- **The RAM market from [XPR Network](https://github.com/ProtonProtocol)** — fixed 0.0020 RA/byte pricing, age-based purchase caps, system Bancor path (`buyramsys`), and a prefunded `ra.resources` stake pool. REX is disabled.
- **Fractal elections and permission epochs** — small-group elections rotate a board onto named permissions; native epoch decay then fades signer weights until the old board cannot act. See [Elections and permission epochs](#elections-and-permission-epochs).
- **Dangling Spring features** — this Spring 2.0 base already includes strong-QC mid-production apply (#1887), paginated `get_accounts_by_authorizers` (#1894), the chaindb slab allocator (#1070 / CHAINB02), and the `fc::xxh3` wrapper (#1868).

## Tetra

[Tetra](https://tetra.earth) is the grid this chain settles. Tetra means four. Proof of attention.

An offer is a record: what it takes, how you know it was done, and a cost or a payment. The payment can be RA, USDC, or any token the offer names. You become a node by offering and by completing offers. The same relation holds at every scale we use: one person, a group of four to six, a region, the planet.

Four faces. **Passport** is who you are, where you are from, and what you offer. **Discovery** is the daily chart, regional then national then global. **Recurve** is governance in those small groups. **Localize** is the house rules of a place you turn on.

RA is the daily attention currency. Level changes how much arrives. Humanity is the ledger under that grid: accounts you can say out loud, permissions that nest, storage at a fixed price, elections whose signer weights fade when the term ends. The app lives at tetra.earth. This repository is the chain. The knowbase is [know.tetra.earth](https://know.tetra.earth).

The work to make this a place a second person can build is [PLAN.md](./PLAN.md). The same pages publish from [`site/`](./site/).

1. [Branches](#branches)
2. [System Token](#system-token)
3. [Core Contracts](#core-contracts)
4. [Elections and permission epochs](#elections-and-permission-epochs)
5. [Supported Operating Systems](#supported-operating-systems)
6. [Binary Installation](#binary-installation)
7. [Build and Install from Source](#build-and-install-from-source)
8. [Bash Autocomplete](#bash-autocomplete)
9. [Roundtables](#roundtables)
10. [Contributing](./CONTRIBUTING.md)
11. [Tetra](#tetra)
12. [Plan](./PLAN.md)

## Branches
The `main` branch is the development branch; do not use it for production. Refer to the [release page](https://github.com/dougbutner/Humanity/releases) for current information on releases, pre-releases, and obsolete releases, as well as the corresponding tags for those releases.

## System Token
The default system token is **RA** (4 decimals). RAM is sold at a governance-set fixed price of **0.0020 RA per byte** (10% fee), matching live XPR. New accounts receive **4444** gift bytes (WebAuthn / Anchor account creation will reuse this later). Users may **purchase** up to **4 MiB** in the first year, then **+2 MiB per year**, hard-capped at **22 MiB**. `ra` can raise a personal extra with `ramlimitset` and can buy or sell beyond that on the Bancor market via `buyramsys` / `sellramsys` (XPR’s permission-gated system path). Anyone may buy RAM; apps are expected to pay user-row RAM. Change price/fee/ceiling with `setramoption`. The core symbol can be changed at build time with `-DCORE_SYMBOL_NAME`.

## Core Contracts
All core contracts ship in this repository under [`contracts/`](./contracts), renamed to the `ra.*` namespace:

| Contract | Purpose |
|---|---|
| `ra.bios` | Chain bootstrapping |
| `ra.boot` | Post-boot activation sequencing |
| `ra.system` | Staking, voting, producers, fixed-price RAM, `buyramsys`, app registry / `loginwithapp`, powerup |
| `ra.token` | Standard token (RA lives here) |
| `ra.msig` | Multisignature proposals |
| `ra.wrap` | Governance transaction wrapper |
| `ra.bpay` / `ra.fees` | Block pay and fee routing. `ra.fees` sends half of each RAM, namebid, and powerup fee to `ra.revenue` |
| `ra.revenue` | Work and producer share of activity fees and system fees |
| `ra.resources` | Subscription CPU/NET rental. Prefund the stake pool by transferring RA with memo `fund`. |
| `ra.authex` | External-key linking. Unsigned `createlink`, or `linksig` with an EM/ED `recover_key` over `"<pubkey>|<account>|<chain>|<nonce>|createlink auth"` |
| `ra.claim` | Relayer `credit`, Humanity-key `claim`, or `claimsig` with a linked EM/ED key ([details](./contracts/ra.claim/FUTURE.md)) |
| `ra.org` | Org backpay: monthly role salaries in bucks, self/manager/peer review, trickle payout |
| `flex.token` | Pure Liquid token (`contracts/ra.pure/flex.token.cpp`). Protocol vaults: `openpool` / `seedpool` / `collectpool` against an Alcor v2 swap. Permissions: [PERMISSIONS.md](./contracts/ra.pure/PERMISSIONS.md). |
| `fractal.perm` | Records a meeting round and sends `updateauth` / `setepoch` to `ra` for a final board |

After `ra.boot` is on `ra`, activate these Spring 2.0 features before deploying `ra.system` (these digests are Spring's, not Leap 4's):

| Feature | Digest |
|---|---|
| `RAM_RESTRICTIONS` | `1812fdb5096fd854a4958eb9d53b43219d114de0e858ce00255bd46569ad2c68` |
| `ONLY_BILL_FIRST_AUTHORIZER` | `2f1f13e291c79da5a2bbad259ed7c1f2d34f697ea460b14b565ac33b063b73e2` |
| `WEBAUTHN_KEY` | `927fdf78c51e77a899f2db938249fb1f8bb38f4e43d9c1f75b190492080cbc34` |
| `EM_ED_KEYS` | `dfc2e8e511691cb1e4c3e0792c48e2e882f74117e08b68b48f987903416bdd86` |
| `ED25519_VERIFY` | `81947d6c8956a9d4e09b48e6e0b4f354d3e2fcef1e2fc701f261bf7ada408b96` |
| `PERMISSION_EPOCH_DECAY` | `f9cfb84d96e355a2fcb684daac13628ff68c94a474b99160baa0fd6f3a452682` |

`RAM_RESTRICTIONS` is what makes `payer=get_self()` safe. `EM_ED_KEYS` raises supported key types to 5 so EM/ED work in authorities and in `recover_key`. `ED25519_VERIFY` whitelists `ed25519_verify`, which checks a standard 64-byte Ed25519 signature over arbitrary message bytes. `recover_key` still checks ED signatures only over the lowercase hex of a 32-byte digest. `PERMISSION_EPOCH_DECAY` turns on native weight fading for elected permissions (see below). Do **not** activate `FORWARD_SETCODE` if `ra` should keep intercepting `setcode`.

## Elections and permission epochs

Antelope permissions do not auto-expire. Named authorities stay in RAM until someone calls `updateauth` or `deleteauth`. Humanity fixes that in the native auth path: **permission epochs** fade every signer weight on a schedule, while fractal **elections** rotate who sits on the board.

### Fractal elections

Recurve (see [WHITEPAPER.md](./WHITEPAPER.md)) elects in small face-to-face groups. The reference election sources live under [`external/Eden/contracts/eden`](./external/Eden) (trimmed from [gofractally/Eden](https://github.com/gofractally/Eden); pin in `UPSTREAM_SHA`). Groups are size 4–6; one winner advances per group until a final board remains.

When an election finishes, `set_board_permission` writes two child permissions on the community account (via `ra::updateauth`, not `eosio`):

| Permission | Threshold | Meaning |
|---|---|---|
| `board.major` | `n * 2 / 3 + 1` | Majority of the board (each member weight 1) |
| `board.minor` | `n + 1 - majority` | Minority complementary threshold |

The next election’s `updateauth` replaces the signer list in the same transaction, so the outgoing board cannot sign the new term (zero overlap). [`contracts/fractal.perm`](./contracts/fractal.perm) stores the round and pushes `updateauth` / `setepoch`. `recordround` takes a Visual-Identity procedure (`classic`, `infinity`, `fastclub`) and format (`election`, `top3`, `multirole`, `roleelect`, `cream`, `roundtable`, `rtpaid`). `infinity` only runs a roundtable. Group 0 on an advancing format is the board. Any other group is stored and does not change a permission.

### Permission epochs

With `PERMISSION_EPOCH_DECAY` active, each permission may carry an `auth_epoch` (`period_sec`, `step`, `start_sec`). Authorization checks use **effective** weights; the stored threshold never moves.

```text
epochs    = (period_sec == 0 || now <= start_sec) ? 0 : (now - start_sec) / period_sec
effective = weight > epochs * step ? weight - epochs * step : 0
```

One and a half periods counts as **one** epoch (integer floor). A factor at weight 0 contributes nothing. The permission is dead when every weight is 0, or when the sum of effective weights is below the threshold—no subset of parties can satisfy it.

| Action | Who | Role |
|---|---|---|
| `setepoch` | Same auth as `updateauth` | Attach or clear epoch config on a permission (`period_sec = 0` turns decay off) |
| `sweepdecay` | Privileged `ra` (from `onblock`) | Unlink and delete child permissions that are already unreachable; `owner` / `active` are left in place and simply fail checks |

Example locked by tests: weights `{3,2,1}`, threshold `4`, `step = 1`, `period_sec = 3600`. After 5400s (one epoch) effective weights are `{2,1,0}`, sum `3 < 4`, so every signer fails while the threshold stays `4`. After three epochs every weight is `0`.

Eden’s board setup calls `setepoch` on `board.major` and `board.minor` with `step = 1` and a period of “time until the next election” (fallback seven days), so a board that is never replaced fades out of power on schedule. Code permission on this chain is `ra.code`, not `eosio.code`.

## Local launch

Boot a single-producer chain with `ra.*` and **RA** (Spring 2.0 feature digests, not Leap 4):

```bash
python3 scripts/launch-devnet.py --reset
```

Needs `channeld` / `chan` / `keyd` (PATH or `build/programs/...`) and contract wasm from `-DBUILD_CONTRACTS=ON` or [`scripts/compile-contracts.sh`](./scripts/compile-contracts.sh) (`--contracts-dir build-contracts`). The same script is the **Compile contracts** workflow (Ubuntu 22.04, CDT 4.1.1). HTTP is `127.0.0.1:8888`. `--no-forward-setcode` skips `FORWARD_SETCODE` and `SAVANNA`. Ctrl-C stops the node.

## Supported Operating Systems
We currently support the following operating systems.
- Ubuntu 22.04 Jammy

Other Unix derivatives such as macOS are tended to on a best-effort basis and may not be full featured. If you aren't using Ubuntu, please visit the "[Build Unsupported OS](./docs/00_install/01_build-from-source/00_build-unsupported-os.md)" page to explore your options.

If you are running an unsupported Ubuntu derivative, such as Linux Mint, you can find the version of Ubuntu your distribution was based on by using this command:
```bash
cat /etc/upstream-release/lsb-release
```
Your best bet is to follow the instructions for your Ubuntu base, but we make no guarantees.

## Binary Installation
This is the fastest way to get started. From the [latest release](https://github.com/dougbutner/Humanity/releases/latest) page, download a binary for one of our [supported operating systems](#supported-operating-systems), or visit the [release tags](https://github.com/dougbutner/Humanity/releases) page to download a binary for a specific version of Humanity.

Once you have a `*.deb` file downloaded for your version of Ubuntu, you can install it as follows:
```bash
sudo apt-get update
sudo apt-get install -y ~/Downloads/humanity*.deb
```
Your download path may vary. If you are in an Ubuntu docker container, omit `sudo` because you run as `root` by default.

Finally, verify Humanity was installed correctly:
```bash
channeld --full-version
```
You should see a [semantic version](https://semver.org) string followed by a `git` commit hash with no errors. For example:
```
v1.0.0-dev1-8a7415a70f2b9c0d1e2f3a4b5c6d7e8f9a0b1c2d
```

## Build and Install from Source
You can also build and install Humanity from source.

### Prerequisites
You will need to build on a [supported operating system](#supported-operating-systems).

Requirements to build:
- C++20 compiler and standard library
- CMake 3.21+
- LLVM 7 - 11 - for Linux only
  - newer versions do not work
- libcurl 7.40.0+
- git
- GMP
- Python 3
- python3-numpy
- zlib

To also build the core contracts under `contracts/`, you will need [CDT](https://github.com/AntelopeIO/cdt) 3.x/4.x. Either configure the node with `-DBUILD_CONTRACTS=ON`, or, with `cdt-cpp` on `PATH`, run [`scripts/compile-contracts.sh`](./scripts/compile-contracts.sh) (wasm under `build-contracts/`). The **Compile contracts** workflow (`.github/workflows/compile-contracts.yml`, Ubuntu 22.04, CDT 4.1.1) runs that script and uploads `.wasm` / `.abi` artifacts. It runs on pull requests that touch `contracts/`, from the Actions tab, or on a push to `main`. The **Node** workflow (`.github/workflows/node.yml`, Ubuntu 22.04) does the unpinned build and `ctest -j 2 -LE _tests`.

### Step 1 - Clone
If you don't have the Humanity repo cloned to your computer yet, open a terminal and navigate to the folder where you want to clone the Humanity repository:
```bash
cd ~/Downloads
```
Clone Humanity using either HTTPS...
```bash
git clone --recursive https://github.com/dougbutner/Humanity.git
```
...or SSH:
```bash
git clone --recursive git@github.com:dougbutner/Humanity.git
```

> ℹ️ **HTTPS vs. SSH Clone** ℹ️
> Both an HTTPS or SSH git clone will yield the same result - a folder named `Humanity` containing our source code. It doesn't matter which type you use.

Navigate into that folder:
```bash
cd Humanity
```

### Step 2 - Checkout Release Tag or Branch
Choose which [release](https://github.com/dougbutner/Humanity/releases) or [branch](#branches) you would like to build, then check it out. If you are not sure, use the [latest release](https://github.com/dougbutner/Humanity/releases/latest). In the example below, replace `v0.0.0` with your selected release tag accordingly:
```bash
git fetch --all --tags
git checkout v0.0.0
```

Once you are on the branch or release tag you want to build, make sure everything is up-to-date:
```bash
git pull
git submodule update --init --recursive
```

### Step 3 - Build
Select build instructions below for a [pinned build](#pinned-reproducible-build) (preferred) or an [unpinned build](#unpinned-build).

> ℹ️ **Pinned vs. Unpinned Build** ℹ️
> We have two types of builds for Humanity: "pinned" and "unpinned." A pinned build is a reproducible build with the build environment and dependency versions fixed by the development team. In contrast, unpinned builds use the dependency versions provided by the build platform. Unpinned builds tend to be quicker because the pinned build environment must be built from scratch. Pinned builds, in addition to being reproducible, ensure the compiler remains the same between builds of different Humanity major versions. Humanity requires the compiler version to remain the same, otherwise its state might need to be recovered from a portable snapshot or the chain needs to be replayed.

> ⚠️ **A Warning On Parallel Compilation Jobs (`-j` flag)** ⚠️
> When building C/C++ software, often the build is performed in parallel via a command such as `make -j "$(nproc)"` which uses all available CPU threads. However, be aware that some compilation units (`*.cpp` files) in Humanity will consume nearly 4GB of memory. Failures due to memory exhaustion will typically, but not always, manifest as compiler crashes. Using all available CPU threads may also prevent you from doing other things on your computer during compilation. For these reasons, consider reducing this value.

> 🐋 **Docker and `sudo`** 🐋
> If you are in an Ubuntu docker container, omit `sudo` from all commands because you run as `root` by default. Most other docker containers also exclude `sudo`, especially Debian-family containers. If your shell prompt is a hash tag (`#`), omit `sudo`.

#### Pinned Reproducible Build
The pinned reproducible build requires Docker. Make sure you are in the root of the `Humanity` repo and then run
```bash
DOCKER_BUILDKIT=1 docker build -f tools/reproducible.Dockerfile -o . .
```
This command will take a substantial amount of time because a toolchain is built from scratch. Upon completion, the current directory will contain a built `.deb` and `.tar.gz` (you can change the `-o .` argument to place the output in a different directory). If needing to reduce the number of parallel jobs as warned above, run the command as,
```bash
DOCKER_BUILDKIT=1 docker build --build-arg CHANNEL_BUILD_JOBS=4 -f tools/reproducible.Dockerfile -o . .
```

#### Unpinned Build
The following instructions are valid for this branch. Other release branches may have different requirements, so ensure you follow the directions in the branch or release you intend to build. If you are in an Ubuntu docker container, omit `sudo` because you run as `root` by default.

Install dependencies:
```bash
sudo apt-get update
sudo apt-get install -y \
        build-essential \
        cmake \
        git \
        libcurl4-openssl-dev \
        libgmp-dev \
        llvm-11-dev \
        python3-numpy \
        file \
        zlib1g-dev
```

To build, make sure you are in the root of the `Humanity` repo, then run the following command:
```bash
mkdir -p build
cd build

cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/usr/lib/llvm-11 ..

make -j "$(nproc)" package
```

Now you can optionally [test](#step-4---test) your build, or [install](#step-5---install) the `*.deb` binary packages, which will be in the root of your build directory.

### Step 4 - Test
Humanity supports the following test suites:

Test Suite | Test Type | [Test Size](https://testing.googleblog.com/2010/12/test-sizes.html) | Notes
---|:---:|:---:|---
[Parallelizable tests](#parallelizable-tests) | Unit tests | Small
[WASM spec tests](#wasm-spec-tests) | Unit tests | Small | Unit tests for our WASM runtime, each short but _very_ CPU-intensive
[Serial tests](#serial-tests) | Component/Integration | Medium
[Long-running tests](#long-running-tests) | Integration | Medium-to-Large | Tests which take an extraordinarily long amount of time to run

When building from source, we recommended running at least the [parallelizable tests](#parallelizable-tests).

#### Parallelizable Tests
This test suite consists of any test that does not require shared resources, such as file descriptors, specific folders, or ports, and can therefore be run concurrently in different threads without side effects (hence, easily parallelized). These are mostly unit tests and [small tests](https://testing.googleblog.com/2010/12/test-sizes.html) which complete in a short amount of time.

You can invoke them by running `ctest` from a terminal in your Humanity build directory and specifying the following arguments:
```bash
ctest -j "$(nproc)" -LE _tests
```

#### WASM Spec Tests
The WASM spec tests verify that our WASM execution engine is compliant with the web assembly standard. These are very [small](https://testing.googleblog.com/2010/12/test-sizes.html), very fast unit tests. However, there are over a thousand of them so the suite can take a little time to run. These tests are extremely CPU-intensive.

You can invoke them by running `ctest` from a terminal in your Humanity build directory and specifying the following arguments:
```bash
ctest -j "$(nproc)" -L wasm_spec_tests
```

We have observed severe performance issues when multiple virtual machines are running this test suite on the same physical host at the same time, for example in a CICD system. This can be resolved by disabling hyperthreading on the host.

#### Serial Tests
The serial test suite consists of [medium](https://testing.googleblog.com/2010/12/test-sizes.html) component or integration tests that use specific paths, ports, rely on process names, or similar, and cannot be run concurrently with other tests. Serial tests can be sensitive to other software running on the same host and they may `SIGKILL` other `channeld` processes. These tests take a moderate amount of time to complete, but we recommend running them.

You can invoke them by running `ctest` from a terminal in your Humanity build directory and specifying the following arguments:
```bash
ctest -L "nonparallelizable_tests"
```

#### Long-Running Tests
The long-running tests are [medium-to-large](https://testing.googleblog.com/2010/12/test-sizes.html) integration tests that rely on shared resources and take a very long time to run.

You can invoke them by running `ctest` from a terminal in your Humanity build directory and specifying the following arguments:
```bash
ctest -L "long_running_tests"
```

### Step 5 - Install
Once you have [built](#step-3---build) Humanity and [tested](#step-4---test) your build, you can install Humanity on your system. Don't forget to omit `sudo` if you are running in a docker container.

We recommend installing the binary package you just built. Navigate to your Humanity build directory in a terminal and run this command:
```bash
sudo apt-get update
sudo apt-get install -y ./humanity_*.deb
```

It is also possible to install using `make` instead:
```bash
sudo make install
```

## Bash Autocomplete
`chan` and `channel-util` offer a substantial amount of functionality. Consider using bash's autocompletion support which makes it easier to discover all their various options.

For our provided `.deb` packages simply install Ubuntu's `bash-completion` package: `apt-get install bash-completion` (you may need to log out/in after installing).

If building from source install the `build/programs/chan/bash-completion/completions/chan` and `build/programs/channel-util/bash-completion/completions/channel-util` files to your bash-completion directory. Refer to [bash-completion's documentation](https://github.com/scop/bash-completion#faq) on the possible install locations.

## Roundtables

Meeting notes and Cursor implementation prompts live in [`roundtables/`](./roundtables/). How to file and run them: [`roundtables/README.md`](./roundtables/README.md).

## Acknowledgements
Humanity is built by [Tetra Grids](https://github.com/TetraGrids) standing on the shoulders of:

- [Spring](https://github.com/AntelopeIO/spring) — the Antelope protocol node software (base: Spring 2.0.0-dev)
- [Antelope reference contracts](https://github.com/AntelopeIO/reference-contracts) — the core system contracts, renamed `ra.*`
- [Wire Network](https://github.com/Wire-Network) — signing for many types
- [Tonomy](https://github.com/Tonomy-Foundation) — the human-first resource model
- [XPR Network / Proton](https://github.com/ProtonProtocol) — the RAM market

Humanity is MIT (see [LICENSE](./LICENSE)), matching current Spring. Third-party libraries keep their own licenses in-tree.

---

<sub><sup>Humanity is the channel in which attention flows. The tetrahedron is the primary force carrier of the universe; the other geometric solids are higher versions of this base encoding.</sup></sub>
