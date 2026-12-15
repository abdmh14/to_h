A lightweight, fast command-line utility written in C that converts any binary or executable file into a C header (.h) byte array, allowing you to embed external files directly into your C programs using #include.

Features

• Zero Dependencies: Uses only standard C libraries (stdio.h and string.h).
• Automatic Array Naming: Automatically generates the byte array variable name from the input filename (e.g., tcc.exe becomes tcc_bin).
• Ultra-Lightweight: Compiles to ~2 KB with Tiny C Compiler (TCC).

Usage


1. Build from source (Optional)

You can download the pre-compiled to_h.exe from the Releases page, or compile it yourself using TCC or GCC:
cmd
tcc to_h.c -o to_h.exe
Utilisez le code avec précaution.

2. Convert a file to .h

Run the tool from the command line by passing the input file and the desired output header file:
cmd
to_h <input_file> <output_header.h>
Utilisez le code avec précaution.
Example:
cmd
to_h tcc.exe tcc.h
Utilisez le code avec précaution.
This generates tcc.h containing:
c
unsigned char tcc_bin[] = {77,90,144,...};
Utilisez le code avec précaution.

3. Embed and extract in your C code

Include the generated header in your C project and write the bytes back to a file when needed:
c
#include <stdio.h>
#include "tcc.h"

int main() {
    FILE *f = fopen("extracted_tcc.exe", "wb");
    if (f) {
        fwrite(tcc_bin, 1, sizeof(tcc_bin), f);
        fclose(f);
    }
    return 0;
}
