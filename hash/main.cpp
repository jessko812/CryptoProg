#include <iostream>
#include <string>
#include <fstream>
#include <cryptopp/cryptlib.h>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/files.h>

using namespace std;
using namespace CryptoPP;

// Функция для вычисления хэша файла SHA224
string CalculateFileHashSHA224(const string& filename) {
    string digest;
    
    try {
        SHA224 hash;
        FileSource(filename.c_str(), true, 
                  new HashFilter(hash, 
                  new HexEncoder(
                  new StringSink(digest))));
    }
    catch(const exception& e) {
        cerr << "Ошибка при вычислении хэша: " << e.what() << endl;
        return "";
    }
    
    return digest;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Использование: " << argv[0] << " <файл>" << endl;
        cout << "Алгоритм: SHA224" << endl;
        return 1;
    }
    
    string filename = argv[1];
    
    // Проверка существования файла
    ifstream file(filename);
    if (!file.good()) {
        cerr << "Ошибка: файл '" << filename << "' не существует или недоступен" << endl;
        return 1;
    }
    file.close();
    
    string hash = CalculateFileHashSHA224(filename);
    
    if (!hash.empty()) {
        cout << "SHA224 хэш файла '" << filename << "':" << endl;
        cout << hash << endl;
    } else {
        return 1;
    }
    
    return 0;
}