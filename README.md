# SilverVault Pro

**Personal precious-metals inventory source preview.** [Try the offline calculator](https://faresnov.com/open-source/inventory-calculator). Native desktop build remains a preview.

[![Automated release](https://github.com/faresnov/silvervault-pro/actions/workflows/release.yml/badge.svg)](https://github.com/faresnov/silvervault-pro/actions/workflows/release.yml) [![Releases](https://img.shields.io/github/v/release/faresnov/silvervault-pro?include_prereleases)](https://github.com/faresnov/silvervault-pro/releases)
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

[All projects and visual demos](https://faresnov.com/#open-source) · [Report an issue](https://github.com/faresnov/silvervault-pro/issues) · [Contribution guide](CONTRIBUTING.md). Please use only fictional reproductions when filing issues.
