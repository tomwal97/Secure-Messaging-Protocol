//
// Created by Tom Wallace on 1/1/2026.
//

#ifndef DOUBLERATCHET_H
#define DOUBLERATCHET_H

#pragma once
#include <string>



class DoubleRatchet {
  public:
    DoubleRatchet();
    ~DoubleRatchet();

    std::string encryptMessage(std::string &message);
    std::string decryptMessage(std::string &ciphertext);

  private:
    // TO DO - Add ratchet state variables (sending and recieving keys)

};



#endif //DOUBLERATCHET_H
