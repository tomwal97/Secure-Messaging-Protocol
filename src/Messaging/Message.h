//
// Created by Tom Wallace on 1/1/2026.
//

#ifndef MESSAGE_H
#define MESSAGE_H
#include <string>
#include "CryptoUtils/CryptoUtils.h"
#pragma once

// Will need to be and can be extended later to include timestampts, encryption metadata, ratchet state etc...


// CURRENTLY EMPTY - Can add helper functions here for message handling later (not needed atm given placeholders)
namespace Messaging {

    class Message {
    public:
        std::string cipherText;
        uint64_t senderPublicKey;
    };

    // client represents a user in this case
    class Client {
    private:
        std::string name;
        CryptoUtils::DiffieHellman diffieHellman;

    public:
        // need modulus and base because each client will need to construct its own diffiehellman object
        Client(const std::string& name, uint64_t modulus, uint64_t base);

        // send and recieve plain and cipher texts
        Message sendMessage(const std::string &plainText, uint64_t receiverPublicKey);
        std::string receiveMessage(const std::string &cipherText, uint64_t senderPublicKey);


        uint64_t getPublicKey() const;
        const std::string& getName() const;

        void dHKeyExchange(uint64_t receiverPublicKey);


    };

    // our "server" or messaging channel (helps visualise what you would see if trying to snoop on message data)
    class Server {
    public:
        void deliverMessage(Client& sender, Client& receiver, const std::string& message);

    };

    void dHMessagingSim();


}



#endif //MESSAGE_H
