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
        std::srand(static_cast<unsigned int>(std::time(nullptr))); // seeds pseudorandom number generator with time of instantiation
    }

    // power function
    long long DiffieHellman::power(long long a, long long b, long long P) {
        if (b == 1)
            return a;
        return static_cast<long long>(std::pow(a, b)) % P; // static cast performs compile time conversion, convert to given type if allowed basically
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
        privateKey = randombytes_uniform(MODULUS - 1) + 1; // random bytes uniform is an unpredictable value between 0 and and upper bound
        publicKey = modExp(BASE, privateKey, MODULUS);
    }

    // compute shared secret - modular exponent using others public key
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

        if (key.size() != crypto_stream_chacha20_KEYBYTES) // 256 bit or 32 bytes required (should be insured when created)
            throw std::runtime_error("Key must be 32 bytes");

        std::string ciphertext(message.size(), '\0'); // allocate space for encrypted output

        // random nonce using libsodium (proper handling important, initially was set to a constant vlaue which was bad)
        unsigned char nonce[crypto_stream_chacha20_NONCEBYTES];
        randombytes_buf(nonce, sizeof nonce); // random nonce!

        // essentially ciphertext = message XOR ChaCHa20 (key, nonce)
        crypto_stream_chacha20_xor(
            reinterpret_cast<unsigned char*>(&ciphertext[0]), reinterpret_cast<const unsigned char*>(message.data()), message.size(), nonce, reinterpret_cast<const unsigned char*>(key.data())
        );
        // this builds [nonce bytes][ciphertext bytes] so decrypt function can first read noncebytes then use said nonce to decrypt the rest
        return std::string(reinterpret_cast<char*>(nonce), sizeof nonce) + ciphertext; // reinterpret cast is used because c++ doesnt allow implicit conversion from char pointer to unsigned char pointer
    }

    // decrypt
    std::string DiffieHellman::decrypt(const std::string &cipherTextWithNonce, const std::string &key) {
        if (sodium_init() < 0)
            throw std::runtime_error("libsodium init failed");

        if (key.size() != crypto_stream_chacha20_KEYBYTES)
            throw std::runtime_error("Key must be 32 bytes");

        // Extract nonce and ciphertext
        const unsigned char* nonce = reinterpret_cast<const unsigned char*>(cipherTextWithNonce.data());
        const unsigned char* ciphertext = reinterpret_cast<const unsigned char*>(cipherTextWithNonce.data() + crypto_stream_chacha20_NONCEBYTES);
        size_t cipherLen = cipherTextWithNonce.size() - crypto_stream_chacha20_NONCEBYTES;

        std::string plaintext(cipherLen, '\0');

        crypto_stream_chacha20_xor(reinterpret_cast<unsigned char*>(&plaintext[0]), ciphertext, cipherLen, nonce,reinterpret_cast<const unsigned char*>(key.data())
        );

        return plaintext;
    }

    // call to get brief explanation of a users public key and how it was generated
    std::string DiffieHellman::explainPublicKey() const {
        std::ostringstream out;
        out << "Public Key = g^private mod p = " << BASE << "^" << privateKey << " mod " << MODULUS << " = " << publicKey;
        return out.str();
    }
    // similar again to above, but with shared secret generation process and values
    std::string DiffieHellman::explainSharedSecret(uint64_t otherPublicKey) const {
        std::ostringstream out;
        out << "Shared Secret = (otherPublicKey)^private mod p = "
            << otherPublicKey << "^" << privateKey << " mod " << MODULUS
            << " = " << modExp(otherPublicKey, privateKey, MODULUS);
        return out.str();
    }

    // simple function to allow for "enter to continue" functionality within user facing elements.
    void waitForEnter(const std::string& message)
    {
        std::cout << message;
        std::cout.flush();

        // Clear any leftover input
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // Wait for Enter
        std::string temp;
        std::getline(std::cin, temp);
    }

    // Function to demonstrate functionality of diffie-hellman key exchange
    void diffieHellmanDemo() {
        uint64_t modulus;
        uint64_t base;

        std::cout << "=-=-=Anonymous Diffie Hellman Key Exchange Demo=-=-=" << std::endl;
        std::cout << std::endl;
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
        uint64_t spongebobSecret = spongebob.computeSharedSecret(patrick.getPublicKey());
        uint64_t patrickSecret = patrick.computeSharedSecret(spongebob.getPublicKey());

        // Display Exchange results
        std::cout << "-- KEYS --\n";
        std::cout << "Spongebob: Public Key:" << spongebob.getPublicKey() << std::endl;
        std::cout << "Maths: " << spongebob.explainPublicKey() << std::endl;
        std::cout << "Patrick: Public Key:" << patrick.getPublicKey() << std::endl;
        std::cout << "Maths:   " << patrick.explainPublicKey() << std::endl;
        std::cout << std::endl;
        waitForEnter("Press ENTER to see shared secrets...");
        std::cout << std::endl;
        std::cout << "-- SHARED SECRETS --\n";
        std::cout << "Spongebob: " << spongebobSecret << std::endl;
        std::cout << "Patrick:   " << patrickSecret << std::endl;

        std::cout << std::endl;
        std::cout << "Both Secrets Match!" << std::endl;
        waitForEnter("Press ENTER to continue 1/3...");

        std::cout << ("------- So why is this cool or secure.... ------") << std::endl;
        std::cout << std::endl;
        waitForEnter("Press ENTER to continue 2/3...");

        std::cout << std::endl;
        std::cout << "==== MITM View (Squidward) ====" << std::endl;
        std::cout << "Squidward sees public values only:" << std::endl;
        std::cout << "p (modulus) = " << modulus << std::endl;
        std::cout << "g (base) = " << base << std::endl;
        std::cout << "Spongebob Public = " << spongebob.getPublicKey() << std::endl;
        std::cout << "Patrick Public = " << patrick.getPublicKey() << std::endl;

        std::cout << "But what squidward does not know or can not see is private keys..." << std::endl;
        std::cout << "Without these private variables, he cant compute the shared secret (g^(ab) mod p) " << std::endl;
        std::cout << "Despite g^a mod p & g^b mod p being public, deriving g^(ab) from them is" << std::endl;
        std::cout << "computationally unfeasible for large p (modulus)" << std::endl;
        std::cout << std::endl;
        std::cout << "This relies on the hardness of the discrete logarithm problem and the," << std::endl;
        std::cout << "Computation Diffie-Hellman assumption." << std::endl;
        std::cout << std::endl;
        std::cout << "This doesn't make Anonymous Diffie-Hellman entirely secure however..." << std::endl;
        std::cout << std::endl;
        waitForEnter("Press ENTER to go continue 3/5...");
        std::cout << std::endl;

        std::cout << "The Anonymous Diffie-Hellman key exchange, in its simplicity," << std::endl;
        std::cout << "fails to appropriately deal with a crucial element of the CIA Triad..." << std::endl;
        std::cout << std::endl;
        std::cout << "AUTHENTICATION!" << std::endl;
        std::cout << std::endl;
        std::cout << "Without a proper method of identity authentication " << std::endl;
        std::cout << "(like using digital signatures, as seen in my messaging protocol simulation!!), " << std::endl;

        std::cout << std::endl;
        waitForEnter("Press ENTER to continue 4/5...");

        std::cout << "A classic MITM attack is 100% possible if the MITM intercepts:" << std::endl;
        std::cout << std::endl;
        std::cout << "1- Spongebob's sends his public key -> Squidward intercepts" << std::endl;
        std::cout << "2- Squidward sends his public key to Patrick (impersonating Spongebob)" << std::endl;
        std::cout << "3- Patrick replies -> Squidward intercepts again" << std::endl;
        std::cout << "4- Now Squidward shares a secret with both Spongebob & Patrick" << std::endl;
        std::cout << "5- Squidward can decrypt and read these messages..." << std::endl;
        std::cout << std::endl;

        waitForEnter("Press ENTER to go back to main screen 5/5...");
}




} // namespace CryptoUtils
