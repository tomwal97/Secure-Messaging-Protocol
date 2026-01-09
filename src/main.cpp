#include <iostream>
#include "CryptoUtils/CryptoUtils.h"
#include "Messaging/Message.h"
#include <sodium.h>

#include "DoubleRatchet/DoubleRatchet.h"


int main() {
  int choice;

  std::cout << "=-=-=-= Thomas's Cryptography Playground... =-=-=-=" << std::endl;
  std::cout << "(1) - Diffie-Hellman Key Exchange Demo; (2) Double Ratchet Messaging Demo";
  std::cout << "(3) - Double Ratchet Messaging Simulation" << std::endl;
  std::cout << "Choose an option! (Enter number corresponding with choice from above...)" << std::endl;

  std::cout << "0 to quit...." << std::endl;

  std::cin >> choice;



  switch (choice) {
    case 1:
      CryptoUtils::diffieHellmanDemo();
      break;
    case 2:
      //DoubleRatchet::doubleRatchetDemo();
      break;
    case 3:
      //Message::messageSim();
      break;
    case 0:
      std::cout << "Exiting program...\n";
      return 0;
    default:
      std::cout << "Invalid choice. Please enter a number from the menu." << std::endl;
  }
  std::cout << "\n"; // extra spacing before showing menu again

  // Example usage of skeleton CryptoUtils functions






  return 0;


}
