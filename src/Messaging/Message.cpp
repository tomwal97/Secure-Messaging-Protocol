//
// Created by Tom Wallace on 1/1/2026.
//

// find out more what this means!!!
#include "Message.h"

#include <iostream>
#include <string>
#include "CryptoUtils/CryptoUtils.h"
#include <sodium.h> // for crypto_generichash


namespace Messaging {

    const int MAX_MESSAGE_LENGTH = 1024;

    // ================== CLIENT =================
    Client::Client(const std::string& name, uint64_t modulus, uint64_t base)
        : name(name), diffieHellman(modulus, base)
    {
        // Each client generates its own Diffie-Hellman key pair
        diffieHellman.generateKeyPair();
    }

    // Sends a message to another client using their public key
    Message Client::sendMessage(const std::string &plainText, uint64_t receiverPublicKey) {
        Message msg;

        // --- Compute shared secret ---
        uint64_t sharedSecret = diffieHellman.computeSharedSecret(receiverPublicKey);

        // --- Hash shared secret to 32-byte key ---
        unsigned char keyBytes[32];
        crypto_generichash(keyBytes, 32,
                           reinterpret_cast<unsigned char*>(&sharedSecret),
                           sizeof(sharedSecret),
                           nullptr, 0);
        std::string key(reinterpret_cast<char*>(keyBytes), 32);

        // --- Encrypt using DiffieHellman::encrypt ---
        msg.cipherText = diffieHellman.encrypt(plainText, key);
        msg.senderPublicKey = diffieHellman.getPublicKey();

        std::cout << "{" << name << "} Sent Encrypted Message\n";



        return msg;
    }


    std::string Client::receiveMessage(const std::string &cipherTextWithNonce, uint64_t senderPublicKey) {
        //Compute shared secret
        uint64_t sharedSecret = diffieHellman.computeSharedSecret(senderPublicKey);

        // Hash shared secret to 32-byte key
        unsigned char keyBytes[32];
        crypto_generichash(keyBytes, 32,reinterpret_cast<unsigned char*>(&sharedSecret),sizeof(sharedSecret),nullptr, 0);
        std::string key(reinterpret_cast<char*>(keyBytes), 32);

        // Decrypt using DiffieHellman::decrypt
        std::string plaintext = diffieHellman.decrypt(cipherTextWithNonce, key);

        std::cout << "{" << name << "} Received and decrypted message\n";

        return plaintext;
    }

    uint64_t Client::getPublicKey() const {
        return diffieHellman.getPublicKey();
    }

    const std::string& Client::getName() const {
        return name;
    }

    // Just prints the shared secret for demonstration purposes
    void Client::dHKeyExchange(uint64_t receiverPublicKey) {
        uint64_t sharedSecret = diffieHellman.computeSharedSecret(receiverPublicKey);
        std::cout << "DH Shared secret: " << sharedSecret << "\n";
    }

    // ============= SERVER =============
    // Simple “server” that shows what it would see and passes message to receiver
    void Server::deliverMessage(Client &sender, Client &receiver, const std::string &message) {
        std::cout << "=============================================================" << std::endl;
        std::cout << "Server received message..." << std::endl;
        std::cout << "Message target Public Key: " << receiver.getPublicKey() << std::endl;
        std::cout << "Sender Public Key: " << sender.getPublicKey() << std::endl;
        std::cout << "Server Message CipherText: " << message << std::endl;
        std::cout << "=============================================================" << std::endl;

        // Decrypt and show message
        std::string decrypted = receiver.receiveMessage(message, sender.getPublicKey());
        std::cout << receiver.getName() << " decrypted: " << decrypted << std::endl;
    }

    // ================== DEMO SIMULATION =================
    void dHMessagingSim() {
        // Demo modulus and base
        uint64_t modulus = 23;
        uint64_t base = 5;
        std::string userName;
        std::string receiverName;
        std::string plainText;

        std::cout << "=-=-=-=-=-=-=- DIFFIE HELLMAN MESSAGING SIMULATION =-=-=-=-=-=-=" << std::endl;
        std::cout << std::endl;

        // Get sender name
        std::cout << "What is your name?: ";
        std::cin >> userName;

        std::cout << "Generating Diffie-Hellman key pair..." << std::endl;
        Client user(userName, modulus, base);

        std::cout << userName << "'s Public Key: " << user.getPublicKey() << std::endl;

        // Get receiver name
        std::cout << "Who is your message for? ";
        std::cin >> receiverName;

        // Create receiver client
        Client receiver(receiverName, modulus, base);

        // Get message
        std::cout << "Message Contents: ";
        // std::cin >> plainText; // This causes bug, cant take in any more characters after space or whitespace

        // need this to fix bug where message getline instantly takes old cin buffer value as input
        // this will clear cin before we take the getline
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // clear leftover newline
        std::getline(std::cin, plainText);

        // Display DH key exchange process
        std::cout << "====----- Key Exchange -----====" << std::endl;
        std::cout << userName << " sends public key to " << receiverName << ": " << user.getPublicKey() << "\n";
        std::cout << receiverName << " sends public key to " << userName << ": " << receiver.getPublicKey() << "\n";

        std::cout << userName << "'s Shared Secret Calculation: \n";
        user.dHKeyExchange(receiver.getPublicKey());

        std::cout << receiverName << "'s Shared Secret Calculation: \n";
        receiver.dHKeyExchange(user.getPublicKey());
        std::cout << std::endl;

        std::cout << "Success! Shared secret established!" << std::endl;
        std::cout << "=============================================================" << std::endl;

        CryptoUtils::waitForEnter();

        if (plainText.empty()) {
            std::cout << "Message cannot be empty\n";
            return;
        }

        if (plainText.size() > MAX_MESSAGE_LENGTH) {
            std::cout << "Message too long (max " << MAX_MESSAGE_LENGTH << " characters)\n";
            return;
        }
        // Check message length
            Server server;

        // Send and deliver message
        Message msg = user.sendMessage(plainText, receiver.getPublicKey());
        server.deliverMessage(user, receiver, msg.cipherText);

        std::cout << std::endl;
        CryptoUtils::waitForEnter();



    }


} // namespace Messaging