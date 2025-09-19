#ifndef AUTOMATO_H
#define AUTOMATO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ESTADOS 52
#define ALFABETO 76 
#define MAX_LINE_LEN 2048
#define MAX_WORD_LEN 256

//declaração das variaveis globais
extern char* state_names[ESTADOS];
extern char alphabet[ALFABETO];
extern int transition_table[ALFABETO][ESTADOS];
extern int final_state_tokens[ESTADOS];
extern int num_states;
extern int num_alphabet_chars;
extern int error_state_q_erro_idx;

// prototipos das funcoes
int load_transition_table(const char* filename);
void run_lexical_analyzer(const char* input_filename, const char* output_filename);
void free_automaton_memory();

#endif // AUTOMATO_H