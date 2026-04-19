package AssetVault

import "core:strings"
import "core:c"
import "base:runtime"

DATA: []runtime.Load_Directory_File = #load_directory("data")

@(export)
LoadFile :: proc "c" (name: cstring, length: ^c.int) -> rawptr {
    context = runtime.default_context()
    for file in DATA {
        // Compare without allocating
        if (name == strings.unsafe_string_to_cstring(file.name)) {
            if length != nil {
                length^ = c.int(len(file.data))
            }
            return raw_data(file.data)
        }
    }

    if length != nil {
        length^ = 0
    }
    return nil
}

// Optional helpers (no allocation, safe for small datasets)

__GetAssetCount__ :: proc() -> int {
    return len(DATA)
}

__GetAssetByIndex__ :: proc(index: int) -> (name: string, data: []u8, ok: bool) {
    if index < 0 || index >= len(DATA) {
        return "", nil, false
    }
    file := DATA[index]
    return file.name, file.data, true
}