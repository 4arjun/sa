#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int start, length;
    char addr[10], label[10], opcode[10], operand[30];
    char mnemonic[10], code[10];
    char symbol[10], symaddr[10];
    char objcode[20]; // temporary buffer for object code
    FILE *inter, *optab, *symtab, *asml, *objc, *leng;

    inter = fopen("intermediate.txt", "r");
    optab = fopen("optab.txt", "r");
    symtab = fopen("symtab.txt", "r");
    asml = fopen("asml.txt", "w");
    objc = fopen("objc.txt", "w");
    leng = fopen("length.txt", "r");

    if (!inter || !optab || !symtab || !asml || !objc || !leng) {
        printf("Error: Could not open one or more files.\n");
        return 1;
    }

    fscanf(leng, "%x", &length);  // Read length in hex

    // Read first line
    if (fscanf(inter, "%s %s %s %s", addr, label, opcode, operand) != 4) {
        printf("Error reading intermediate file.\n");
        return 1;
    }

    // Handle START
    if (strcmp(opcode, "START") == 0) {
        start = (int)strtol(operand, NULL, 16); // Hex conversion
        fprintf(asml, "%-6s\t%-6s\t%-6s\t%-6s\t%-10s\n", "~", label, opcode, operand, "~");
        fprintf(objc, "H^%-6s^%06X^%06X\n", label, start, length);

        if (fscanf(inter, "%s %s %s %s", addr, label, opcode, operand) != 4) {
            printf("No instructions after START.\n");
            return 1;
        }
    } else {
        start = 0;
    }

    fprintf(objc, "T^%06X^", start);

    // Process instructions
    while (strcmp(opcode, "END") != 0) {
        int found = 0;
        rewind(optab);
        while (fscanf(optab, "%s %s", mnemonic, code) != EOF) {
            if (strcmp(mnemonic, opcode) == 0) {
                found = 1;

                // Lookup symbol
                rewind(symtab);
                int sym_found = 0;
                while (fscanf(symtab, "%s %s", symbol, symaddr) != EOF) {
                    if (strcmp(symbol, operand) == 0) {
                        snprintf(objcode, sizeof(objcode), "%s%s", code, symaddr);
                        fprintf(objc, "%s^", objcode);
                        fprintf(asml, "%-6s\t%-6s\t%-6s\t%-6s\t%-10s\n",
                                addr, label, opcode, operand, objcode);
                        sym_found = 1;
                        break;
                    }
                }
                if (!sym_found) {
                    snprintf(objcode, sizeof(objcode), "%s0000", code);
                    fprintf(objc, "%s^", objcode);
                    fprintf(asml, "%-6s\t%-6s\t%-6s\t%-6s\t%-10s\n",
                            addr, label, opcode, operand, objcode);
                }
                break;
            }
        }

        if (!found) {
            // Handle WORD
            if (strcmp(opcode, "WORD") == 0) {
                int temp = atoi(operand);
                fprintf(objc, "%06X^", temp);
                fprintf(asml, "%-6s\t%-6s\t%-6s\t%-6s\t%06X\n", addr, label, opcode, operand, temp);
            }
            // Handle BYTE
            else if (strcmp(opcode, "BYTE") == 0) {
                if (operand[0] == 'C') {
                    for (int i = 2; i < (int)strlen(operand) - 1; i++)
                        fprintf(objc, "%02X", operand[i]);
                    fprintf(objc, "^");
                } else if (operand[0] == 'X') {
                    for (int i = 2; i < (int)strlen(operand) - 1; i++)
                        fprintf(objc, "%c", operand[i]);
                    fprintf(objc, "^");
                }
                fprintf(asml, "%-6s\t%-6s\t%-6s\t%-6s\t%s\n", addr, label, opcode, operand, operand);
            }
            // RESW/RESB or unknown
            else {
                fprintf(asml, "%-6s\t%-6s\t%-6s\t%-6s\n", addr, label, opcode, operand);
            }
        }

        // Read next instruction safely
        if (fscanf(inter, "%s %s %s %s", addr, label, opcode, operand) != 4)
            break;
    }

    // End of program
    fprintf(asml, "%-6s\t%-6s\t%-6s\t%-6s\t%-10s\n", "~", label, opcode, operand, "~");
    fprintf(objc, "\nE^%06X\n", start);

    fclose(optab);
    fclose(symtab);
    fclose(asml);
    fclose(objc);
    fclose(inter);
    fclose(leng);

    printf("Pass 2 completed successfully.\n");
    return 0;
}
