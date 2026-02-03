# Secure Messaging Protocol (Client - Client)
## Authored by Thomas Wallace

---
Educational C++ implementation of a secure one-to-one messaging protocol inspired by the Double Ratchet algorithm used in modern secure messengers like signal.

The goal of this project is to explore the design and implementation of secure messaging protocols, with a focus on forward secrecy and post-compromise security.

---

## Scope

- One-to-one client messaging
- Online only (no offline message storage)
- No identity authentication (yet)
- Cryptography primitives implemented via libraries (no custom primitives)
- 2 Components: Diffie-Hellman Key exchange demonstration, and then a mini signal simulator.
- 
## Change in Scope

Due to time and ability limitations, the scope of the project needs to be limited down.
- For now, it contains a complete modular arithmetic anonymous diffie hellman key exchange demonstration and message sim.
- In not so distant future, it will include an authenticated diffie hellman using elliptic curve cryptography.
- And eventually a final goal would be to include a double ratchet algorithm that uses the above key exchange method.

## Objectives

- Implement a basic client-to-client messaging protocol in C++
- Explore Diffie–Hellman key exchange
- Implement symmetric and Diffie–Hellman ratcheting
- Understand state management in secure protocols
- Practice safe cryptographic engineering (library-based primitives)

---

## High-Level Design

At a high level, the protocol consists of:

- A server simulation responsible for sending and receiving messages
- Message headers carrying protocol metadata
- Cryptographic primitives used for key exchange, key derivation, and authenticated encryption

