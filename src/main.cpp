#include <iostream>
#include "CryptoUtils/CryptoUtils.h"
#include "Messaging/Message.h"

int main() {
  std::cout << "Hello Secure messaging world! lol" << std::endl;

  // Example usage of skeleton CryptoUtils functions
  auto keys = CryptoUtils::generateKeyPair();
  std::cout << "Generated key pair (public, private): " << keys.first << keys.second << std::endl;

  return 0;


}