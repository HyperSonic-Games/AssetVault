/*
HyperSonic Games Open Source License (HSG-OSL)
Copyright (c) 2025 HyperSonic-Games

This license governs the use, modification, and distribution of [PROJECT NAME]
and any derivative works. By using or contributing to this software, you agree
to the following terms:

Permissions:
  - You may use, copy, modify, merge, publish, distribute, sublicense, and/or
    sell copies of the Software, subject to the conditions below.
  - All copies or substantial portions of the Software must include this
    license and the original copyright notice.

Modifications & Contributions:
  - Mods or derivative works must be free of charge and released under an
    OSI-approved open source license.
  - Modifications must clearly indicate that they are based on **AssetVault**.
  - All contributions must include proper attribution to **HyperSonic-Games**,
    specifying the mod’s relationship to the original project.
  - When a contribution, fix, or improvement is incorporated into the official
    project, credit must appear in the following format:

      // Fix by: [MODDER NAME]
      // Description: Brief description of the fix or improvement
      code

Responsibilities & Disclaimers:
  - **HyperSonic-Games** provides the Software "as is" and does not guarantee any
    functionality, safety, or quality of mods or contributions.
  - Contributors are responsible for the integrity and safety of their modifications.
  - **HyperSonic-Games** may, at their discretion, acknowledge, merge, or use improvements
    from contributions in the official project but is not required to include the
    full mod code.

Objective:
  This license encourages open collaboration while protecting the original
  authorship of [PROJECT NAME], ensuring that improvements remain freely
  available and properly attributed.

Warranty:
  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE, OR NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES, OR OTHER
  LIABILITY, ARISING FROM THE SOFTWARE OR USE OF MODIFICATIONS.
*/
#ifndef ASSET_VAULT_H
#define ASSET_VAULT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

// -----------------------------
// Function pointer types
// -----------------------------
typedef void* (*LoadFileProc)(const char* name, int* length);

// -----------------------------
// Global function pointers
// -----------------------------
extern LoadFileProc LoadFile;

// -----------------------------
// Load the vault library and setup function pointers
// -----------------------------
int AssetVault_LoadVault(const char* library_path);

#ifdef __cplusplus
}
#endif

// -----------------------------
// Implementation
// -----------------------------
#ifdef ASSET_VAULT_IMPLEMENTATION

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
static HMODULE s_handle = NULL;
#else
static void* s_handle = NULL;
#endif

LoadFileProc LoadFile = 0;
int AssetVault_LoadVault(const char* library_path) {
#ifdef _WIN32
    s_handle = LoadLibraryA(library_path);
    if (!s_handle) return 0;

    LoadFile = (LoadFileProc)GetProcAddress(s_handle, "LoadFile");
    if (!LoadFile) return 0;
#else
    s_handle = dlopen(library_path, RTLD_NOW);
    if (!s_handle) return 0;

    LoadFile = (LoadFileProc)dlsym(s_handle, "LoadFile");
    if (!LoadFile) return 0;
#endif
    return 1; // success
}

#ifdef __cplusplus
}
#endif

#endif // ASSET_VAULT_IMPLEMENTATION

#endif // ASSET_VAULT_H
