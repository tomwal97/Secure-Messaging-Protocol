//
// Created by Tom Wallace on 1/1/2026.
//
#include <string>
#include <utility>

#ifndef CRYPTOUTILS_H
#define CRYPTOUTILS_H

// FUNCTION DECLARATIONS ONLY, DEFINITIONS GO in .cpp file


#include <sodium.h>  // optional if you use sodium functions

namespace CryptoUtils {

    void diffieHellmanDemo();
    void waitForEnter(const std::string& message = "Press ENTER to continue...");

    class DiffieHellman {

    private:
        uint64_t MODULUS;
        uint64_t BASE;
        uint64_t privateKey;
        uint64_t publicKey;
        uint64_t sharedSecret;

    public:
        // Constructor
        DiffieHellman(uint64_t p, uint64_t g);

        // Core functions
        long long power(long long a, long long b, long long P);
        uint64_t modExp(uint64_t base, uint64_t exponent, uint64_t modulus) const;
        void generateKeyPair();
        uint64_t computeSharedSecret(uint64_t otherPublicKey) const;


        // Encryption and decryption using ChaCha20
        std::string encrypt(const std::string &message, const std::string &key);
        std::string decrypt(const std::string &cipherText, const std::string &key);

        // GETTERS
        uint64_t getPublicKey() const;

        std::string explainPublicKey() const;
        std::string explainSharedSecret(uint64_t otherPublicKey) const;


    };




} // namespace CryptoUtils




#endif //CRYPTOUTILS_H
