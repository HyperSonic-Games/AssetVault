package lib

import "core:dynlib"


Vault :: struct {
    LoadFile: proc "c" (name: cstring, length: ^int) -> rawptr,
    __GetAssetMap__: proc()  -> map[string][]byte, // Internal do not use
    __handle: dynlib.Library
}

LoadVault :: proc(path: string) -> Vault {
    vault: Vault
    count, ok := dynlib.initialize_symbols(&vault, path)

    if !ok {
        panic("__ERROR_LOADING_ASSET_VAULT__")
    }
    return vault
}