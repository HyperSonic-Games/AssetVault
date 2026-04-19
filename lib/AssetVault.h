#ifndef ASSET_VAULT_H
#define ASSET_VAULT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

typedef const void* (*LoadFileProc)(const char* name, int* length);


extern LoadFileProc LoadFile;


int  AssetVault_LoadVault(const char* library_path);
void AssetVault_UnloadVault(void);

#ifdef __cplusplus
}
#endif


// Implementation
#ifdef ASSET_VAULT_IMPLEMENTATION

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
static HMODULE s_handle = NULL;
#else
static void* s_handle = NULL;
#endif

LoadFileProc LoadFile = NULL;


// Load
int AssetVault_LoadVault(const char* library_path) {
    if (!library_path) return 0;

#ifdef _WIN32
    s_handle = LoadLibraryA(library_path);
    if (!s_handle) return 0;

    LoadFile = (LoadFileProc)GetProcAddress(s_handle, "LoadFile");
    if (!LoadFile) {
        FreeLibrary(s_handle);
        s_handle = NULL;
        return 0;
    }
#else
    s_handle = dlopen(library_path, RTLD_NOW);
    if (!s_handle) return 0;

    LoadFile = (LoadFileProc)dlsym(s_handle, "LoadFile");
    if (!LoadFile) {
        dlclose(s_handle);
        s_handle = NULL;
        return 0;
    }
#endif

    return 1;
}


// Unload
void AssetVault_UnloadVault(void) {
    if (!s_handle) return;

#ifdef _WIN32
    FreeLibrary(s_handle);
#else
    dlclose(s_handle);
#endif

    s_handle = NULL;
    LoadFile = NULL;
}

#ifdef __cplusplus
}
#endif

#endif // ASSET_VAULT_IMPLEMENTATION

#endif // ASSET_VAULT_H