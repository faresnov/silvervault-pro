# SilverVault Pro: engineering guide

## 1. Run the standalone inventory calculator

From the repo root use `python -m http.server 8000` and visit http://localhost:8000/tools/inventory.html. It is independent of the Windows native launcher and uses no live price feeds or persistent holdings. Add fictional lots by entering description, gross troy ounces, purity (fraction 0–1), acquisition cost (optional) and a manual reference price. Delete any lot or download a JSON report. Closing or refreshing discards the session.

For a test example, 2 gross troy oz at 0.999 purity gives 1.998 fine troy oz. At a fictional reference price of $25/fine oz, estimated reference value is $49.95. This demonstrates arithmetic only; it is not a recommendation, quote or valuation guarantee. Acquisition cost is a user-entered total lot cost; unknown cost remains unknown rather than treated as zero.

## 2. Data contract

Each lot has id (unique), label (nonblank), grossOz (finite positive), purity (finite >0 and ≤1), costUsd (null or finite nonnegative). Reference price is finite nonnegative USD per fine troy oz. Fine ounces = gross × purity; value = total fine ounces × manually entered price; difference = reference value minus known total cost only when all costs are supplied. All outputs are estimates. No fees, tax, spread or investment signal is calculated in this calculator.

## 3. Native snapshot

The original v1.5 source remains in source/. Follow source/BUILD.txt on appropriate tooling; this preview includes no native binary and the Windows build has not been validated. Network data is disabled by default; never commit saved vaults or exports. The CI checks the standalone inventory module and JavaScript syntax of the existing embedded interface.

```sh
node --test tools/inventory.test.mjs
node tools/check-interface.mjs
```

## Privacy and contributions

Use invented examples in issues and pull requests. Do not upload personal, employer, or research records. See CONTRIBUTING.md and LICENSE.
