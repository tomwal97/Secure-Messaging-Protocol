//
// Created by Tom Wallace on 1/1/2026.
//

#ifndef DOUBLERATCHET_H
#define DOUBLERATCHET_H

#pragma once
#include <string>
#include <vector>

#include "../CryptoUtils/CryptoUtils.h"


class DoubleRatchet {
  public:
    DoubleRatchet(); // default constructor
    ~DoubleRatchet(); // deconstructor

    // initialise ratchet with a shared secret using Diffie Hellman
    void initialise(const std::string& sharedSecret);

    // ecrypt a message using the sending chain
    std::string encryptMessage(std::string &plaintext);
    // decrypt using the recieving chain
    std::string decryptMessage(std::string &ciphertext);

    // perform a new DH ratchet when recieving a new DH public key
    void performRatchet(const CryptoUtils::DiffieHellman& newPublicKey);

    // advance the symettric ratchet for sending / receiving messages
    void advanceSendingChain();
    void advanceReceivingChain();

    // getters
    std::string getRootKey() const;
    std::string getSendingChainKey() const;
    std::string getReceivingChainKey() const;
private:
    // root key for the ratchet
    std::string rootKey;

    // chain keys for sending and recieving
    std::string sendingChainKey;
    std::string receivingChainKey;

    // current DH key pair for this party
    CryptoUtils::DiffieHellman dhKeyPair;

    // previous DH public key received from other person
    CryptoUtils::DiffieHellman previousDHPublic;

    // message counters (used for key derivation)
    uint32_t sendingMessageNumber;
    uint32_t receivingMessageNumber;

    // helper functions for key derivation
    std::string kdfRoot(const std::string& rootKey, const std::string& dhOutput);
    std::string kdfChain(const std::string& chainKey);


  private:
    // TO DO - Add ratchet state variables (sending and recieving keys)

};



#endif //DOUBLERATCHET_H
