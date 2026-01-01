//
// Created by Tom Wallace on 1/1/2026.
//
#include <string>
#include <utility>

#ifndef CRYPTOUTILS_H
#define CRYPTOUTILS_H

// FUNCTION DECLARATIONS ONLY, DEFINITIONS GO in .cpp file

namespace CryptoUtils {
    // placeholder for generating a key pair
    std::pair<std::string, std::string> generateKeyPair();

    // placeholder for computing shared secret
    std::string computeSharedSecret(const std::string &privateKey, const std::string &publicKey);

    // placeholder for encrypting a message
    std::string encrypt(const std::string &message, const std::string &key);

    // placeholder for decrypting a message
    std::string decrypt(const std::string &cipherText, const std::string &key);

};



#endif //CRYPTOUTILS_H
