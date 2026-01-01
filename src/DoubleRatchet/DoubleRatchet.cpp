//
// Created by Tom Wallace on 1/1/2026.
//

#include "DoubleRatchet.h"

DoubleRatchet::DoubleRatchet() {
  // TO DO - Initialize ratchet keys and state

  }

  DoubleRatchet::~DoubleRatchet() {
    // Cleanup if necessary
  }

  std::string DoubleRatchet::encryptMessage(std::string &message) {
    // TO DO  - Implement Double Ratcet algorithm
    return "encrypted_" + message;

  }

  std::string DoubleRatchet::decryptMessage(std::string &ciphertext) {
    return "decrypted_" + ciphertext;
  }
