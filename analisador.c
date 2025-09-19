#include "automato.h"

/**
 * @brief executa o analisador lexico no arquivo de entrada e escreve os tokens no arquivo de saida
 * 
 * @param input_filename nome do arquivo de entrada
 * @param output_filename nome do arquivo de saida
 */
void run_lexical_analyzer(const char* input_filename, const char* output_filename) {
    FILE* input_file = fopen(input_filename, "r");
    if (!input_file) {
        perror("Erro ao abrir arquivo de entrada");
        return;
    }
    FILE* output_file = fopen(output_filename, "w");
    if (!output_file) {
        perror("Erro ao criar arquivo de saida");
        fclose(input_file);
        return;
    }
    int c;
    char word_buffer[MAX_WORD_LEN];
    int buffer_pos = 0;
    int initial_state_idx = 0; // q0 eh sempre o indice 0

    void process_word_buffer() {
        if (buffer_pos == 0) return;
        word_buffer[buffer_pos] = '\0';
        int current_state_idx = initial_state_idx;
        for (int i = 0; word_buffer[i] != '\0'; i++) {
            int char_idx = -1;
            for(int j=0; j < num_alphabet_chars; ++j) { if(alphabet[j] == word_buffer[i]) char_idx = j; }

            if (char_idx == -1) {
                current_state_idx = error_state_q_erro_idx;
                break;
            }
            current_state_idx = transition_table[char_idx][current_state_idx];
            if (current_state_idx == error_state_q_erro_idx) break;
        }
        if (current_state_idx != error_state_q_erro_idx) {
            int token = final_state_tokens[current_state_idx];
            if (token != -1) {
                fprintf(output_file, "%d", token);
            } else {
                fprintf(stderr, "Erro lexico: Palavra invalida ou incompleta '%s'.\n", word_buffer);
                fprintf(output_file, "%d", -1);
            }
        } else {
            fprintf(stderr, "Erro lexico: Palavra mal formada '%s'.\n", word_buffer);
            fprintf(output_file, "%d", -1);
        }
        buffer_pos = 0;
    }

    while ((c = fgetc(input_file)) != EOF) {
        int is_actually_a_delimiter = 1;
        if ((c == '+' || c == '-') && buffer_pos == 0) {
            int next_c = fgetc(input_file);
            ungetc(next_c, input_file);
            if (isdigit(next_c)) is_actually_a_delimiter = 0;
        }

        int is_delim = 0;
        if(isspace(c) || c == '+' || c == '-' || c == '*' || c == '/' || c == '<' || c == '>' || c == '=' || c == '!' || c == '(' || c == ')' || c == '{' || c == '}' || c == ';') is_delim = 1;

        if (is_delim && is_actually_a_delimiter) {
            process_word_buffer();
            if (isspace(c)) {
                fputc(c, output_file);
            } else {
                char potential_token[3] = {c, 0, 0};
                int next_c = fgetc(input_file);
                
                if (c == '/' && next_c == '*') {
                    buffer_pos = 0;
                    word_buffer[buffer_pos++] = c;
                    word_buffer[buffer_pos++] = next_c;
                    int prev_c = 0;
                    while ((c = fgetc(input_file)) != EOF) {
                        // quando encontrar quebra de linha, para
                        if (c == '\n') { 
                            ungetc(c, input_file); 
                            break; 
                        }
                        if (buffer_pos < MAX_WORD_LEN -1) word_buffer[buffer_pos++] = c;
                        if (prev_c == '*' && c == '/') break;
                        prev_c = c;
                    }
                    process_word_buffer();
                } else if ((c == '=' && next_c == '=') || (c == '!' && next_c == '=')) {
                    potential_token[1] = next_c;
                    strcpy(word_buffer, potential_token);
                    buffer_pos = 2;
                    process_word_buffer();
                } else {
                    strcpy(word_buffer, potential_token);
                    buffer_pos = 1;
                    process_word_buffer();
                    if (next_c != EOF) ungetc(next_c, input_file);
                }
            }
        } else {
            if (buffer_pos < MAX_WORD_LEN - 1) word_buffer[buffer_pos++] = c;
        }
    }
    // 
    process_word_buffer();
    fclose(input_file);
    fclose(output_file);
    printf("Analise concluida. Saida gerada em '%s'.\n", output_filename);
}