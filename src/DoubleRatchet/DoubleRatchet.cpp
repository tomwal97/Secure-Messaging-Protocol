//
// Created by Tom Wallace on 1/1/2026.
//

#include "DoubleRatchet.h"
#include <stdexcept>
#include <iostream>

/*
DoubleRatchet::DoubleRatchet()
    : sendingMessageNumber(0), receivingMessageNumber(0)
{
    // TODO: Initialize dhKeyPair, rootKey, sendingChainKey, receivingChainKey
    // generate diffie hellman key pair
    uint64_t publicKey = dhKeyPair.getPublicKey();
    uint64_t


}


DoubleRatchet::~DoubleRatchet() {
    // TODO: Cleanup sensitive data if necessary
}

void DoubleRatchet::initialize(const std::string& sharedSecret) {
    // TODO: Initialize root key and sending/receiving chain keys using sharedSecret
}

std::string DoubleRatchet::encryptMessage(const std::string& plaintext) {
    // TODO: Advance sending chain, encrypt message, and return ciphertext
    return ""; // placeholder
}

std::string DoubleRatchet::decryptMessage(const std::string& ciphertext) {
    // TODO: Advance receiving chain, decrypt message, and return plaintext
    return ""; // placeholder
}

void DoubleRatchet::performDHRatchet(const CryptoUtils::DiffieHellman& newDHPublic) {
    // TODO: Perform DH ratchet using newDHPublic, update rootKey and chain keys
}

void DoubleRatchet::advanceSendingChain() {
    // TODO: Derive next sendingChainKey from current sendingChainKey
}

void DoubleRatchet::advanceReceivingChain() {
    // TODO: Derive next receivingChainKey from current receivingChainKey
}

std::string DoubleRatchet::getRootKey() const {
    return rootKey; // placeholder
}

std::string DoubleRatchet::getSendingChainKey() const {
    return sendingChainKey; // placeholder
}

std::string DoubleRatchet::getReceivingChainKey() const {
    return receivingChainKey; // placeholder
}

CryptoUtils::DiffieHellman DoubleRatchet::getCurrentDH() const {
    return dhKeyPair; // placeholder
}

std::string DoubleRatchet::kdfRoot(const std::string& rootKey, const std::string& dhOutput) {
    // TODO: Key derivation function for root key
    return ""; // placeholder
}

std::string DoubleRatchet::kdfChain(const std::string& chainKey) {
    // TODO: Key derivation function for chain keys
    return ""; // placeholder
}
*/