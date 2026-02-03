#include <iostream>
#include "CryptoUtils/CryptoUtils.h"
#include "Messaging/Message.h"
#include <sodium.h>


#include "DoubleRatchet/DoubleRatchet.h"


int main() {
  int choice;

  std::cout << "               =-=-=-= Thomas' Secure Messaging Protocol =-=-=-=" << std::endl;
  std::cout << std::endl;
  std::cout << "| (1) - Anonymous Diffie-Hellman (MA) Key Exchange Demonstration           |" << std::endl;
  std::cout << std::endl;

  std::cout << "| (2) - Anonymous Diffie-Hellman (MA) Messaging Simulation                 |" << std::endl;
  std::cout << std::endl;

  std::cout << "| (*) - Authenticated Diffie-Hellman (ECC) Key Exchange Demonstration      |" << std::endl;
  std::cout << std::endl;


  std::cout << "| (*) - Authenticated Diffie-Hellman (ECC) Messaging Simulation            |" << std::endl;
  std::cout << std::endl;
  std::cout << "| (*) - * = Not Complete Coming Soon!...                                                |" << std::endl;
  std::cout << std::endl;
  std::cout << "Choose an option!: Enter number corresponding with choice from above... [0 to quit...]" << std::endl;

  std::cout << std::endl;

  std::cin >> choice;

  switch (choice) {
    case 1:
      CryptoUtils::diffieHellmanDemo();
      break;
    case 2:
      Messaging::dHMessagingSim();
      break;
    case 3:
      // ecc demo
      break;
    case 0:
      std::cout << "EXIT: program exiting...";
      return 0;
    default:
      std::cout << "Invalid choice. Please enter a number from the menu." << std::endl;
  }
  std::cout << "\n";
  main();

  return 0;

}
