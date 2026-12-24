# Genesis Files

## Humanity

`channel_genesis.json` is the reference genesis for a Humanity devnet, using the default build-time `CHANNEL_ROOT_KEY`. Production deployments should generate their own root key and pass `-DCHANNEL_ROOT_KEY` at build time.

After `ra.boot` is on `ra`, and before `ra.authex`, `ra.claim`, or any election permission (`fractal.perm` `setelection` / `recordround`), activate these three features. The digests are the builtin specs in `libraries/chain/protocol_feature_manager.cpp`. `scripts/launch-devnet.py` activates them. `tutorials/bios-boot-tutorial/bios-boot-tutorial.py` activates them on `ra` in the same order.

| Feature | Digest |
| --- | --- |
| `EM_ED_KEYS` | `dfc2e8e511691cb1e4c3e0792c48e2e882f74117e08b68b48f987903416bdd86` |
| `ED25519_VERIFY` | `81947d6c8956a9d4e09b48e6e0b4f354d3e2fcef1e2fc701f261bf7ada408b96` |
| `PERMISSION_EPOCH_DECAY` | `f9cfb84d96e355a2fcb684daac13628ff68c94a474b99160baa0fd6f3a452682` |

```bash
chan push action ra activate '["dfc2e8e511691cb1e4c3e0792c48e2e882f74117e08b68b48f987903416bdd86"]' -p ra@active
chan push action ra activate '["81947d6c8956a9d4e09b48e6e0b4f354d3e2fcef1e2fc701f261bf7ada408b96"]' -p ra@active
chan push action ra activate '["f9cfb84d96e355a2fcb684daac13628ff68c94a474b99160baa0fd6f3a452682"]' -p ra@active
```

## Historical reference geneses

These geneses are kept for reference and interop testing only:

## Vaulta Mainnet

See also: https://github.com/CryptoLions/EOS-MainNet

## Jungle testnet

See also: https://github.com/CryptoLions/EOS-Jungle-Testnet

## Kylin testnet

See also: https://github.com/cryptokylin/CryptoKylin-Testnet

## API Nodes

- [Greymass API Nodes](https://www.greymass.com/endpoints)
