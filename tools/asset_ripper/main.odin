package main

import "core:os/os2"
import "core:fmt"
import Vault "../../lib"

main :: proc() {
       if len(os2.args) < 3 {
        fmt.println("Usage: dump_assets <vault_path> <output_folder>")
        return
    }

    vault_path := os2.args[1]
    output_dir := os2.args[2]
    vault := Vault.LoadVault(vault_path)

    assets := vault.__GetAssetMap__()

    os2.mkdir(output_dir)

    for asset in assets {
        file, _ := os2.create(asset)
        os2.write(file, assets[asset])
    }
}