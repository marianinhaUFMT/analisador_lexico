#include "automato.h"

// variaveis globais
char* state_names[ESTADOS];
char alphabet[ALFABETO];
int transition_table[ALFABETO][ESTADOS];
int final_state_tokens[ESTADOS];
int num_states = 0;
int num_alphabet_chars = 0;
int error_state_q_erro_idx = -1;


/**
 * @brief retorna o indice do estado dado o nome
 * 
 * @param name nome do estado
 * @return indice do estado ou -1 se nao encontrado
 */
static int get_state_index(const char* name) {
    for (int i = 0; i < num_states; i++) {
        if (strcmp(state_names[i], name) == 0) return i;
    }
    return -1;
}
/**
 * @brief retorna o indice do caractere no alfabeto
 * 
 * @param c caractere
 * @return indice do caractere ou -1 se nao encontrado
 */
static int get_char_index(char c) {
    for (int i = 0; i < num_alphabet_chars; i++) {
        if (alphabet[i] == c) return i;
    }
    return -1;
}

/**
 * @brief carrega a tabela de transicao a partir de um arquivo CSV
 * 
 * @param filename nome do arquivo
 * @return 1 se o carregamento for bem-sucedido, 0 caso contrario
 */
int load_transition_table(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Erro ao abrir o arquivo da tabela de transicao");
        return 0;
    }

    char line[MAX_LINE_LEN];

    if (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = 0;
        printf("Debug (HEADER): Linha completa lida: \"%s\"\n", line);
        char* current = line;
        if (*current == ';') current++;
        while (*current != '\0' && num_states < ESTADOS) {
            char* next_semicolon = strchr(current, ';');
            size_t length = next_semicolon ? (next_semicolon - current) : strlen(current);
            if (length > 0) {
                char state_buffer[MAX_WORD_LEN];
                strncpy(state_buffer, current, length);
                state_buffer[length] = '\0';
                printf("Debug (ESTADO): Registrando estado [%d]: '%s'\n", num_states, state_buffer);
                state_names[num_states] = strdup(state_buffer);
                if (strcmp(state_buffer, "q_erro") == 0) error_state_q_erro_idx = num_states;
                num_states++;
            }
            if (next_semicolon == NULL) break;
            current = next_semicolon + 1;
        }
    }

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = 0;
        char* line_ptr = line;
        char* symbol_str = strsep(&line_ptr, ";");
        if (symbol_str == NULL) continue;
        if (strcmp(symbol_str, "termino") == 0) {
            for (int i = 0; i < num_states; i++) {
                char* token_val_str = strsep(&line_ptr, ";");
                final_state_tokens[i] = token_val_str ? atoi(token_val_str) : -1;
            }
            break;
        }
        if(strlen(symbol_str) > 0) alphabet[num_alphabet_chars] = symbol_str[0];
        for (int i = 0; i < num_states; i++) {
            char* next_state_name = strsep(&line_ptr, ";");
            transition_table[num_alphabet_chars][i] = (next_state_name && strlen(next_state_name) > 0) ? get_state_index(next_state_name) : error_state_q_erro_idx;
        }
        num_alphabet_chars++;
    }

    int current_alphabet_size = num_alphabet_chars;
    for (int i = 0; i < current_alphabet_size; i++) {
        char lower_c = alphabet[i];
        if (islower(lower_c)) {
            char upper_c = toupper(lower_c);
            if (get_char_index(upper_c) == -1 && num_alphabet_chars < ALFABETO) {
                alphabet[num_alphabet_chars] = upper_c;
                for (int j = 0; j < num_states; j++) {
                    transition_table[num_alphabet_chars][j] = transition_table[i][j];
                }
                num_alphabet_chars++;
            }
        }
    }
    
    fclose(file);
    printf("Tabela carregada com sucesso: %d estados e %d simbolos no alfabeto.\n", num_states, num_alphabet_chars);
    return 1;
}

/**
 * @brief libera a memoria alocada para os nomes dos estados
 * 
 */
void free_automaton_memory() {
    for (int i = 0; i < num_states; i++) {
        free(state_names[i]);
    }
}