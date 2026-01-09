//
// Created by Tom Wallace on 1/1/2026.
//

#include "CryptoUtils.h"
#include <cmath>
#include <iostream>
#include <ctime>
#include <sodium.h>
// uint64_t
#include <cstdint>
#include <sstream>



namespace CryptoUtils {
    // Constructor
    DiffieHellman::DiffieHellman(uint64_t p, uint64_t g) : MODULUS(p), BASE(g) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
    }

    // power function
    long long DiffieHellman::power(long long a, long long b, long long P) {
        if (b == 1)
            return a;
        return static_cast<long long>(std::pow(a, b)) % P;
    }

    // modular exponentiation
    uint64_t DiffieHellman::modExp(uint64_t base, uint64_t exponent, uint64_t modulus) const {
        uint64_t result = 1;
        base %= modulus;
        while (exponent > 0) {
            if (exponent % 2 == 1)
                result = (result * base) % modulus;
            exponent >>= 1;
            base = (base * base) % modulus;
        }
        return result;
    }

    // generate key pair
    void DiffieHellman::generateKeyPair() {
        // random number less than modulus for privateKey using libsodium randombytes
        privateKey = randombytes_uniform(MODULUS - 1) + 1;
        publicKey = modExp(BASE, privateKey, MODULUS);
    }

    // compute shared secret
    uint64_t DiffieHellman::computeSharedSecret(uint64_t otherPublicKey) const {
        return modExp(otherPublicKey, privateKey, MODULUS);
    }
    // getters
    uint64_t DiffieHellman::getPublicKey() const {
        return publicKey;
    }



    // encrypt
    std::string DiffieHellman::encrypt(const std::string &message, const std::string &key) {
        if (sodium_init() < 0)
            throw std::runtime_error("libsodium init failed");

        if (key.size() != crypto_stream_chacha20_KEYBYTES)
            throw std::runtime_error("Key must be 32 bytes");

        std::string ciphertext(message.size(), '\0');

        // random nonce using libsodium (proper handling important, initially was set to constant which was bad)
        unsigned char nonce[crypto_stream_chacha20_NONCEBYTES];
        randombytes_buf(nonce, sizeof nonce); // random nonce!

        crypto_stream_chacha20_xor(
            reinterpret_cast<unsigned char*>(&ciphertext[0]),
            reinterpret_cast<const unsigned char*>(message.data()),
            message.size(),
            nonce,
            reinterpret_cast<const unsigned char*>(key.data())
        );

        return std::string(reinterpret_cast<char*>(nonce), sizeof nonce) + ciphertext;
    }

    // decrypt
    std::string DiffieHellman::decrypt(const std::string &cipherTextWithNonce, const std::string &key) {
        if (sodium_init() < 0)
            throw std::runtime_error("libsodium init failed");

        if (key.size() != crypto_stream_chacha20_KEYBYTES)
            throw std::runtime_error("Key must be 32 bytes");

        std::string plaintext(cipherTextWithNonce.size(), '\0');

        unsigned char nonce[crypto_stream_chacha20_NONCEBYTES];
        memcpy(nonce, cipherTextWithNonce.data(), crypto_stream_chacha20_NONCEBYTES); //------------------- IMPLEMENT PROPER NONCE HANDLING

        crypto_stream_chacha20_xor(
            reinterpret_cast<unsigned char*>(&plaintext[0]),
            reinterpret_cast<const unsigned char*>(cipherTextWithNonce.data()),
            cipherTextWithNonce.size(),
            nonce,
            reinterpret_cast<const unsigned char*>(key.data())
        );

        return std::string(reinterpret_cast<char*>(nonce), sizeof nonce) + plaintext;
    }
    std::string DiffieHellman::explainPublicKey() const {
        std::ostringstream out;
        out << "Public Key = g^private mod p = "
            << BASE << "^" << privateKey << " mod " << MODULUS
            << " = " << publicKey;
        return out.str();
    }

    std::string DiffieHellman::explainSharedSecret(uint64_t otherPublicKey) const {
        std::ostringstream out;
        out << "Shared Secret = (otherPublicKey)^private mod p = "
            << otherPublicKey << "^" << privateKey << " mod " << MODULUS
            << " = " << modExp(otherPublicKey, privateKey, MODULUS);
        return out.str();
    }



    // Function to demonstrate functionality of diffie-hellman key exchange
    void diffieHellmanDemo() {
        uint64_t modulus;
        uint64_t base;

        std::cout << "=-=-=Diffie Hellman Key Exchange Demo=-=-=" << std::endl;
        std::cout << "Please enter a prime modulus!: " << std::endl;
        std::cin >> modulus;
        std::cout << "Please enter a base! (must be less than modulus remember...): " << std::endl;
        std::cin >> base;

        // 2 users Alice and Bob created - maybe ad an adversary in here??
        DiffieHellman spongebob(modulus, base);
        DiffieHellman patrick(modulus, base);

        // generate keys for them both
        spongebob.generateKeyPair();
        patrick.generateKeyPair();

        // key exchange (exchanging public keys and computing shared secrets)
        uint64_t aliceSecret = spongebob.computeSharedSecret(patrick.getPublicKey());
        uint64_t bobSecret = patrick.computeSharedSecret(spongebob.getPublicKey());

        // Display Exchange results
        std::cout << "-- KEYS --\n";
        std::cout << "Spongebob: Public Key:" << spongebob.getPublicKey() << std::endl;
        std::cout << "Maths: " << spongebob.explainPublicKey() << std::endl;
        std::cout << "Patrick: Public Key:" << patrick.getPublicKey() << std::endl;
        std::cout << "Maths:   " << patrick.explainPublicKey() << std::endl;

        std::cout << "-- SHARED SECRETS --\n";
        std::cout << "Spongebob: " << spongebob.explainSharedSecret(patrick.getPublicKey()) << std::endl;
        std::cout << "Patrick:   " << patrick.explainSharedSecret(spongebob.getPublicKey()) << std::endl;

        if (aliceSecret == bobSecret) {
            std::cout << "Success Both Secrets Match!" << std::endl;
        }
        else {
            std::cout << "Failure Both Secrets do not match!" << std::endl;
        }

        std::cout << ("------- So why is this cool or secure.... ------") << std::endl;

        std::cout << "==== MITM View (Squidward) ====" << std::endl;
        std::cout << "Squidward sees public values only:" << std::endl;
        std::cout << "p (modulus) = " << modulus << std::endl;
        std::cout << "g (base) = " << base << std::endl;
        std::cout << "Spongebob Public = " << spongebob.getPublicKey() << std::endl;
        std::cout << "Patrick Public = " << patrick.getPublicKey() << std::endl;

        std::cout << "But what squidward does not know or can not see is private keys..." << std::endl;
        std::cout << "He cant compute g^(ab) mod p and therefore, he cant (like others)" << std::endl;
        std::cout << "solve the discrete logorithm problem as it is simply computationally" << std::endl;
        std::cout << "unfeasible for large p (modulus)" << std::endl;


}
} // namespace CryptoUtils
