# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [0.3.0] - 2026-12-10

### Added

- `proc` bodies parsed as `braced_script`; `switch -matchvar`/`-indexvar` arguments exposed as nodes, optional `then` in `if`/`elseif`, braced words in concatenations, negated words.
- `raw_braced_word` for `reinplace` and `*.livecheck.regex` arguments, including PortGroup aliases (`github.livecheck.regex` etc).
- Expanded `extra/portfile-language.json` (new PortGroups/options).
- Corpus tests for the new Tcl forms (24 cases).
- C, Go, Rust and Python bindings (crate/package not yet published).
- Nix flake devShell with full binding toolchains.

### Changed

- `grammar.js` migrated to ESM; parser regenerated with tree-sitter CLI 0.27 (ABI 15).

### Fixed

- `variant` options (`description`/`requires`/`conflicts`) no longer swallow the trailing body.

## [0.2.0] - 2026-10-06

### Added

- Initial release of the Portfile grammar for tree-sitter (`source.portfile`).
- Emacs major mode (`extra/emacs/portfile-ts-mode/`) - later moved to its own repository.

[Unreleased]: https://github.com/judaew/tree-sitter-portfile/compare/v0.3.0...HEAD
[0.3.0]: https://github.com/judaew/tree-sitter-portfile/compare/v0.2.0...v0.3.0
[0.2.0]: https://github.com/judaew/tree-sitter-portfile/releases/tag/v0.2.0
