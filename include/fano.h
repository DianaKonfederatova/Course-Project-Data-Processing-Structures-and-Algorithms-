#ifndef FANO_H
#define FANO_H

struct FanoSymbol {
    unsigned char symbol;
    double probability;
    int code[20];      
    int codeLength;   
};

bool file_opening_to_binary(const char* filename, int frequency[256], long long& total_bytes);

#endif