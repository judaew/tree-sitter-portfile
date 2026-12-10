package tree_sitter_portfile_test

import (
	"testing"

	tree_sitter "github.com/tree-sitter/go-tree-sitter"
	tree_sitter_portfile "github.com/judaew/tree-sitter-portfile/bindings/go"
)

func TestCanLoadGrammar(t *testing.T) {
	language := tree_sitter.NewLanguage(tree_sitter_portfile.Language())
	if language == nil {
		t.Errorf("Error loading Portfile grammar")
	}
}
