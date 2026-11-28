#ifndef FANO_H
#define FANO_H

struct FanoSymbol {
    unsigned char symbol;
    double probability;
    int code[20];      
    int codeLength;   
};

bool file_opening_to_binary(const char* filename, int frequency[256], long long& total_bytes);
FanoSymbol* prepare_alphabet(int frequency[256], long long total_bytes, int unique_count);
void sort_symbols(FanoSymbol* symbols, int unique_count);
int find_median(FanoSymbol* P, int L, int R);
void Fano(FanoSymbol* P, int L, int R, int k);
void print_fano_table(FanoSymbol* symbols, int unique_count);
void encode_file(const char* input_file, const char* output_file, FanoSymbol* symbols, int unique_count, long long total_bytes);

#endif