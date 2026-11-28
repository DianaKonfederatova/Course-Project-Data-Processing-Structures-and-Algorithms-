#include "fano.h"
#include <iostream>
#include <fstream>

bool file_opening_to_binary(const char* filename, int frequency[256], long long& total_bytes){
    std::cout << "Прочтение файла в бинарном режиме:\n";
    std::ifstream file(filename, std::ios::binary);
    if(!file.is_open()){
        std::cout << "Не удалось открыть и прочитать файл\n";
        return false;
    }

    char byte;
    total_bytes = 0;

    while(file.get(byte)){
        frequency[(unsigned char)byte]++;
        total_bytes++;
    }

    
    file.close();

    int count_unique_symbols = 0;
    for(int i = 0; i < 256; i++){
        if(frequency[i] > 0){
            count_unique_symbols++;
        }
    }

    std::cout << "Общее количество байт: " << total_bytes << "\n";
    std::cout << "Количество уникальных символов: " << count_unique_symbols << "\n";
    return true;
}

void sort_symbols(FanoSymbol* symbols, int unique_count){
    for (int j = 0; j < unique_count - 1; j++) {
        for (int i = 0; i < unique_count - 1 - j; i++) {
            if (symbols[i].probability < symbols[i + 1].probability) {
                FanoSymbol temp = symbols[i];
                symbols[i] = symbols[i + 1];
                symbols[i + 1] = temp;
            }
        }
    } 
}

FanoSymbol* prepare_alphabet(int frequency[256], long long total_bytes, int unique_count){
    FanoSymbol* symbols = new FanoSymbol[unique_count];
    int idx = 0;

    for(int i = 0; i < 256; i++){
        if(frequency[i] > 0){
            symbols[idx].symbol = i;
            symbols[idx].probability = (double)frequency[i] / total_bytes;
            symbols[idx].codeLength = 0;
            
            for (int j = 0; j < 20; j++) {
                symbols[idx].code[j] = 0;
            }
            
            idx++;
        }
    }

    sort_symbols(symbols, unique_count);

    return symbols;
}