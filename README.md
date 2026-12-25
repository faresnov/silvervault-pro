# SilverVault Pro

**Personal precious-metals inventory source preview.** [Try the offline calculator](https://faresnov.com/open-source/inventory-calculator). Native desktop build remains a preview.

[![Automated release](https://github.com/faresnov/silvervault-pro/actions/workflows/release.yml/badge.svg)](https://github.com/faresnov/silvervault-pro/actions/workflows/release.yml) [![Releases](https://img.shields.io/github/v/release/faresnov/silvervault-pro?include_prereleases)](https://github.com/faresnov/silvervault-pro/releases)

## Start here

[Product overview and worked example](https://faresnov.com/software/silvervault-pro) · [Versioned release v1.5.1-preview.1](https://github.com/faresnov/silvervault-pro/releases/tag/v1.5.1-preview.1) · [Technical guide](docs/ENGINEERING_GUIDE.md) · [Try offline calculator](https://faresnov.com/open-source/inventory-calculator)

**Documented fictional example:** Fictional gross troy weight: **2 oz** · Purity: **99.9%** · Fine troy weight: **1.998 oz** · At fictional $25/fine oz: **$49.95**.

This is an arithmetic example, not a market valuation or investment recommendation. The browser calculator has no persistent holdings or live price feed.
A privacy-oriented personal precious-metal inventory and market-analysis desktop application. This public **1.5 source snapshot** is based on a personal experimental project; the app's private starter holdings and preferences have been removed. No executable binaries, saved vaults, price history or personal financial records are included.

## Features
- Inventory and acquisition-cost tracking, manual quotes and dealer comparison
- Optional online silver/gold quote and historical price retrieval
- Interactive illustrative bullion viewer and market charts
- Historical comparisons, user-controlled scenario simulation and export/restore
- Local Windows application data storage; no account or hosted database

## Repository structure
- `source/index.html`: HTML/CSS/JavaScript interface
- `source/vault.c`: Windows desktop launcher and loopback HTTP/file bridge
- `source/asm.py`, `source/libs.py`, `source/compile`, `source/rsrc.s`: original cross-build tooling and Windows resources

## Build
The original build expects Linux x86-64, GCC, Python 3, GNU binutils supporting `i386pep`, and LLVM 19.1's shared library. Microsoft Edge is needed to run the Windows build. See [source/BUILD.txt](source/BUILD.txt). The public source snapshot was syntax-checked but the Windows executable was not rebuilt in this environment. Use development builds cautiously; the project is experimental.

## Privacy and limitations
Starts with an empty inventory and automatic network requests disabled. Use the application's settings to enable live data. External market feeds may change, fail, be delayed, or impose usage restrictions. Never commit your `Vault.json`, exported account information, or personal trade records. Historical comparisons and illustrative signals are **not validated predictions or individualized investment recommendations**. The software does not place trades. Inspect and test the source before relying on it.

## Author and license
Fares Al-Shubeilat · [Professional portfolio](https://faresnov.com)

MIT for the original project code. Third-party services and trademarks retain their respective rights.

## v1.5.1-preview.1 release

Preserved privacy-sanitized v1.5 desktop source plus a new platform-independent inventory calculator.

- [Source releases](https://github.com/faresnov/silvervault-pro/releases)
- [Engineering tutorial & reference](docs/ENGINEERING_GUIDE.md)
- [Changelog](CHANGELOG.md)
- [Contribution guide](CONTRIBUTING.md)

## Explore related projects

- [SilverVault iOS](https://github.com/faresnov/silvervault-ios) — Swift inventory model and mobile source preview

[All ten software projects and worked examples](https://faresnov.com/engineering#catalog) · [Report an issue](https://github.com/faresnov/silvervault-pro/issues) · [Contribution guide](CONTRIBUTING.md). Please use only fictional reproductions when filing issues.

## Cite this software

Al-Shubeilat, F. (2026). *SilverVault Pro* (v1.5.1-preview.1) [Computer software]. [Versioned source release](https://github.com/faresnov/silvervault-pro/releases/tag/v1.5.1-preview.1). Use [CITATION.cff](CITATION.cff) and [ORCID 0009-0005-3147-0691](https://orcid.org/0009-0005-3147-0691) to identify the author and exact version. No DOI is asserted for this release.
