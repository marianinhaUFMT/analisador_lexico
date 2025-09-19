#include "automato.h"

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Uso: %s <arquivo_tabela.csv> <arquivo_entrada.txt> <arquivo_saida.txt>\n", argv[0]);
        return 1;
    }

    const char* table_file = argv[1];
    const char* input_file = argv[2];
    const char* output_file = argv[3];

    for(int i=0; i<ESTADOS; i++) { final_state_tokens[i] = -1; }

    if (load_transition_table(table_file)) {
        run_lexical_analyzer(input_file, output_file);
    }

    free_automaton_memory();

    return 0;
}