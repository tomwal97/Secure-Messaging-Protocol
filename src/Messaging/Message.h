//
// Created by Tom Wallace on 1/1/2026.
//

#ifndef MESSAGE_H
#define MESSAGE_H
#include <string>
#pragma once

// Will need to be and can be extended later to include timestampts, encryption metadata, ratchet state etc...

struct Message {
    std::string sender;
    std::string reciever;
    std::string content;

    int messageNumber;

    // Message function declaration - Definition in .cpp file
    Message(const std::string &s, const std::string &r, const std::string &c, int num)
        : sender(s), reciever(r), content(c), messageNumber(num) {}

};



#endif //MESSAGE_H
