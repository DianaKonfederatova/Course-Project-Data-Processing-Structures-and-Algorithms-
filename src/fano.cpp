#include "fano.h"
#include <iostream>
#include <fstream>
#include <cmath>  
#include "list.h"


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

int find_median(FanoSymbol* P, int L, int R){
    double S_L = 0;

    for (int i = L; i <= R - 1; i++) {
        S_L = S_L + P[i].probability;
    }
    
    double S_R = P[R].probability;
    int m = R;
    
    while (S_L >= S_R) {
        m = m - 1;
        S_L = S_L - P[m].probability;
        S_R = S_R + P[m].probability;
    }
    
    return m;
}

void Fano(FanoSymbol* P, int L, int R, int k) {
    if (L < R) {
        
        int m = find_median(P, L, R);

        for (int i = L; i <= R; i++) {
            if (i <= m) {
                P[i].code[k] = 0; 
            } else {
                P[i].code[k] = 1; 
            }
            P[i].codeLength++;   
        }

        Fano(P, L, m, k + 1);
        Fano(P, m + 1, R, k + 1);
    }
}

void print_fano_table(FanoSymbol* symbols, int unique_count) {
    std::cout << "\n=== Таблица кодов Фано ===\n";
    std::cout << "ai\t| Pi \t| Li \t| Кодовое слово\n";
    std::cout << "--------|-------|-------|--------------\n";
    
    double Lmidle = 0;
    double H = 0;
    
    for (int i = 0; i < unique_count; i++) {
        if (symbols[i].symbol >= 32 && symbols[i].symbol <= 126) {
            std::cout << "'" << (char)symbols[i].symbol << "'";
        } else if (symbols[i].symbol >= 128) {
            char temp[2] = {(char)symbols[i].symbol, '\0'};
            transcodingCP866_for_UTF8(temp, 1);
        } else {
            std::cout << (int)symbols[i].symbol;
        }
        
        std::cout << "  |\t " << symbols[i].probability;
        
        std::cout << " |\t " << symbols[i].codeLength;
        
        std::cout << " |\t ";
        for (int j = 0; j < symbols[i].codeLength; j++) {
            std::cout << symbols[i].code[j];
        }
        std::cout << "\n";
        
        Lmidle += symbols[i].probability * symbols[i].codeLength;
        
        if (symbols[i].probability > 0) {
            H -= symbols[i].probability * log2(symbols[i].probability);
        }
    }
    
    std::cout << "\n________________________________________________\n";
    double sum_probabilities = 0;
    for (int i = 0; i < unique_count; i++) {
        sum_probabilities += symbols[i].probability;
    }
    std::cout << "Сумма вероятностей: " << sum_probabilities << "\n";
    std::cout << "H = " << H << "\n";
    std::cout << "Lmidle = " << Lmidle << "\n";
    std::cout << "Условие Lmidle < H + 1: ";
    if (Lmidle < H + 1) {
        std::cout << "Неравенство выполняется (" << Lmidle << " < " << (H + 1) << ")\n";
    } else {
        std::cout << "Неравенство не выполняется (" << Lmidle << " >= " << (H + 1) << ")\n";
    }
}

void encode_file(const char* input_file, const char* output_file, 
                 FanoSymbol* symbols, int unique_count, long long total_bytes) {
    
    FanoSymbol* table[256] = {};
    for (int i = 0; i < unique_count; i++)
        table[symbols[i].symbol] = &symbols[i];
    
    std::ifstream in(input_file, std::ios::binary);
    std::ofstream out(output_file, std::ios::binary);
    
    unsigned char buf = 0;
    int bits = 0;
    long long total_bits = 0;
    
    char byte;
    while (in.get(byte)) {
        FanoSymbol* s = table[(unsigned char)byte];
        for (int i = 0; i < s->codeLength; i++) {
            buf = (buf << 1) | s->code[i];
            bits++;
            total_bits++;
            if (bits == 8) {
                out.put(buf);
                buf = 0;
                bits = 0;
            }
        }
    }
    
    if (bits > 0) {
        buf <<= (8 - bits);
        out.put(buf);
    }
    
    in.close();
    out.close();
    
    long long encoded_size = (total_bits + 7) / 8;
    double ratio = (double)total_bytes / encoded_size;
    
    std::cout << "\nУПАКОВКА ФАЙЛА\n";
    std::cout << "Исходный размер: " << total_bytes << " байт\n";
    std::cout << "Закодированный размер: " << encoded_size << " байт\n";
    std::cout << "Коэффициент сжатия: " << ratio << "\n";
}