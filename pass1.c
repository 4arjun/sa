#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char opcode[15], operand[30], label[15];
    char optab_opcode[15], optab_value[15];
    int locctr, start, length;

    FILE *inp, *symtab, *optab, *inter, *leng;

    // Open files
    inp = fopen("input.txt", "r");
    symtab = fopen("symtab.txt", "w");
    optab = fopen("optab.txt", "r");
    inter = fopen("intermediate.txt", "w");
    leng = fopen("length.txt", "w");

    if (!inp || !symtab || !optab || !inter || !leng) {
        printf("Error: Could not open one or more files.\n");
        return 1;
    }

    char line[100];

    // Read first line
    fgets(line, sizeof(line), inp);
    int tokens = sscanf(line, "%s %s %s", label, opcode, operand);

    // Handle START
    if (strcmp(opcode, "START") == 0) {
        locctr = (int)strtol(operand, NULL, 16);
        start = locctr;
        fprintf(inter, "%-8X%-8s%-8s%s\n", locctr, label, opcode, operand);
    } else {
        locctr = 0;
        start = 0;
        // If no START, process the first line inside loop
        strcpy(line, line); // line already contains first instruction
    }

    // Process each line
    while (fgets(line, sizeof(line), inp) != NULL) {
        tokens = sscanf(line, "%s %s %s", label, opcode, operand);

        // Handle lines with no label
        if (tokens == 2) {
            strcpy(operand, opcode);
            strcpy(opcode, label);
            strcpy(label, "**");
        }

        // Check for END directive
        if (strcmp(opcode, "END") == 0) break;

        // Write to symbol table
        if (strcmp(label, "**") != 0) {
            fprintf(symtab, "%-8s%04X\n", label, locctr);
        }

        // Write to intermediate file
        fprintf(inter, "%-8X%-8s%-8s%s\n", locctr, label, opcode, operand);

        // Search OPTAB
        rewind(optab);
        int found = 0;
        while (fscanf(optab, "%s %s", optab_opcode, optab_value) == 2) {
            if (strcmp(opcode, optab_opcode) == 0) {
                locctr += 3; // All instructions assumed size 3
                found = 1;
                break;
            }
        }

        // Handle assembler directives
        if (!found) {
            if (strcmp(opcode, "WORD") == 0) locctr += 3;
            else if (strcmp(opcode, "RESW") == 0) locctr += 3 * atoi(operand);
            else if (strcmp(opcode, "RESB") == 0) locctr += atoi(operand);
            else if (strcmp(opcode, "BYTE") == 0) {
                if (operand[0] == 'C') locctr += strlen(operand) - 3;
                else if (operand[0] == 'X') locctr += (strlen(operand) - 3) / 2;
            }
        }
    }

    // Write END line to intermediate file
    fprintf(inter, "%-8X%-8s%-8s%s\n", locctr, "**", "END", operand);

    // Program length
    length = locctr - start;
    printf("\nProgram length: %X\n", length);
    fprintf(leng, "%X", length);

    // Close files
    fclose(leng);
    fclose(inp);
    fclose(optab);
    fclose(symtab);
    fclose(inter);

    printf("Pass 1 completed successfully.\n");
    return 0;
}
