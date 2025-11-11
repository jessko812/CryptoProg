#include <iostream>
#include <fstream>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/pwdbased.h>
#include <cryptopp/sha.h>
#include <cryptopp/osrng.h>
#include <cryptopp/files.h>

using namespace std;
using namespace CryptoPP;

// Простая функция для генерации ключа из пароля
void DeriveKey(const string& password, CryptoPP::byte* key, CryptoPP::byte* salt) {
    PKCS5_PBKDF2_HMAC<SHA256> pbkdf;
    CryptoPP::byte unused = 0;
    pbkdf.DeriveKey(key, 16, unused, 
                   (const CryptoPP::byte*)password.data(), password.size(),
                   salt, 8, 1000);
}

// Функция шифрования
void EncryptFile(const string& inputFile, const string& outputFile, const string& password) {
    AutoSeededRandomPool prng;
    
    // Генерируем соль и IV
    CryptoPP::byte salt[8], iv[16], key[16];
    prng.GenerateBlock(salt, 8);
    prng.GenerateBlock(iv, 16);
    
    // Создаем ключ из пароля
    DeriveKey(password, key, salt);
    
    // Шифруем файл
    CBC_Mode<AES>::Encryption encryptor(key, 16, iv);
    FileSource(inputFile.c_str(), true,
        new StreamTransformationFilter(encryptor,
            new FileSink(outputFile.c_str())
        )
    );
    
    // Добавляем соль и IV в начало зашифрованного файла
    fstream file(outputFile, ios::in | ios::out | ios::binary);
    string content;
    file.seekg(0);
    content.assign(istreambuf_iterator<char>(file), istreambuf_iterator<char>());
    
    file.seekp(0);
    file.write((char*)salt, 8);
    file.write((char*)iv, 16);
    file.write(content.c_str(), content.size());
    file.close();
    
    cout << "Файл зашифрован: " << outputFile << endl;
}

// Функция расшифрования
void DecryptFile(const string& inputFile, const string& outputFile, const string& password) {
    // Читаем соль и IV из файла
    ifstream file(inputFile, ios::binary);
    CryptoPP::byte salt[8], iv[16];
    file.read((char*)salt, 8);
    file.read((char*)iv, 16);
    file.close();
    
    // Создаем ключ из пароля
    CryptoPP::byte key[16];
    DeriveKey(password, key, salt);
    
    // Расшифровываем файл (пропускаем соль и IV)
    CBC_Mode<AES>::Decryption decryptor(key, 16, iv);
    
    // Создаем временный файл для данных без заголовка
    string tempFile = outputFile + ".tmp";
    ifstream inFile(inputFile, ios::binary);
    ofstream outTemp(tempFile, ios::binary);
    
    // Пропускаем 24 байта (соль + IV)
    inFile.seekg(24);
    outTemp << inFile.rdbuf();
    inFile.close();
    outTemp.close();
    
    // Расшифровываем
    FileSource(tempFile.c_str(), true,
        new StreamTransformationFilter(decryptor,
            new FileSink(outputFile.c_str())
        )
    );
    
    // Удаляем временный файл
    remove(tempFile.c_str());
    
    cout << "Файл расшифрован: " << outputFile << endl;
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        cout << "Использование: " << argv[0] << " encrypt/decrypt входной_файл выходной_файл пароль" << endl;
        return 1;
    }
    
    string operation = argv[1];
    string inputFile = argv[2];
    string outputFile = argv[3];
    string password = argv[4];
    
    // Проверка существования файла
    ifstream test(inputFile);
    if (!test) {
        cout << "Ошибка: файл '" << inputFile << "' не существует" << endl;
        return 1;
    }
    test.close();
    
    try {
        if (operation == "encrypt") {
            EncryptFile(inputFile, outputFile, password);
        } else if (operation == "decrypt") {
            DecryptFile(inputFile, outputFile, password);
        } else {
            cout << "Неизвестная операция. Используйте encrypt или decrypt" << endl;
            return 1;
        }
    } catch(const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}