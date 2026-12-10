# tree-sitter-portfile

[![License][license]](LICENSE)
![Version][tag]

MacPorts Portfile grammar for [tree-sitter](https://github.com/tree-sitter/tree-sitter). A Portfile is a Tcl script, so this is a simplified Tcl grammar plus dedicated nodes for the constructs that matter to MacPorts: `PortSystem`, `PortGroup`, `variant`, `platform`, `subport`, phase hooks (`pre-`/`post-`), `reinplace`, `livecheck.regex`, and more.

## Example

```tcl
# -*- coding: utf-8; mode: tcl; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- vim:fenc=utf-8:ft=tcl:et:sw=4:ts=4:sts=4

PortSystem          1.0
PortGroup           github 1.0

github.setup        example foo 1.0.0 v
revision            0

categories          devel
maintainers         {judaew @judaew} openmaintainer
license             MIT

checksums           sha256 0be2d4e31c5... \
                    rmd160 9a1b2cde... \
                    size   12345

description         Tools for doing useful things with files

variant docs description "Install documentation" {
    depends_lib-append  port:doxygen
}

platform darwin 23 {
    configure.args-append --with-sdk=/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk
}

post-destroot {
    reinplace "s|/old/path|${prefix}|g" ${destroot}${prefix}/bin/foo
}

if {${os.major} < 22} {
    universal_variant no
}
```

## Usage

Scope: `source.portfile`, file type: `Portfile`.

### Emacs

Use [portfile-ts-mode](https://github.com/judaew/portfile-ts-mode), an Emacs major mode for editing MacPorts Portfiles built on this grammar (highlighting, indentation with argument alignment, completion, imenu, MacPorts commands).

For local development, `make emacs` installs the shared library into Emacs' tree-sitter directory (`~/.emacs.d/tree-sitter/`):

```sh
make emacs
```

### C

Build the static and shared libraries (plus the pkg-config file) with `make`:

```sh
make
make install PREFIX=/usr/local
pkg-config --cflags --libs tree-sitter-portfile
```

Or with CMake:

```sh
cmake -S . -B build
cmake --build build
cmake --install build
```

### Rust

```toml
tree-sitter-portfile = { git = "https://github.com/judaew/tree-sitter-portfile" }
```

Publication to crates.io is planned (see [Roadmap](#roadmap)).

### Go

Importable from the repository module as-is:

```go
import portfile "github.com/judaew/tree-sitter-portfile/bindings/go"
```

### Python

Not on PyPI yet; install from a checkout:

```sh
pip install .
```

## Development

The Nix flake provides the tree-sitter CLI, Node, Rust, Go, and Python:

```sh
nix develop
```

Regenerate the parser after changing `grammar.js`, then run the tests:

```sh
tree-sitter generate
tree-sitter test       # corpus tests in test/corpus/
```

`src/parser.c` and related files are generated, commit them together with
your `grammar.js` changes. The `Makefile`, `CMakeLists.txt`, and `bindings/`
boilerplate is maintained via `tree-sitter init -u`.

Without Nix, use npm (`tree-sitter-cli` is a devDependency):

```sh
npm install
npm run lint   # eslint grammar.js
```

## Roadmap

- [ ] `queries/highlights.scm` syntax highlighting for editors other than Emacs
  (Neovim, Helix, Zed, ...)
- [ ] CI via `tree-sitter/parser-test-action` (Linux/macOS/Windows)
- [ ] Smoke test: parse the full `macports-ports` tree and fail on `ERROR` nodes
- [ ] Publish bindings: crates.io, PyPI (npm/Maven Central later, if needed)
- [ ] Node.js binding (currently disabled)

## Related

- [portfile-ts-mode](https://github.com/judaew/portfile-ts-mode) Emacs mode

## References

- [MacPorts Guide](https://guide.macports.org/)
- [MacPorts Wiki](https://trac.macports.org/)

## License

MIT, see [LICENSE](LICENSE).

[license]: https://img.shields.io/github/license/judaew/tree-sitter-portfile?logo=github
[tag]: https://img.shields.io/github/v/tag/judaew/tree-sitter-portfile
