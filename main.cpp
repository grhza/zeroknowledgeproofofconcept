// main.cpp
// The ultimate testing grounds. We shall see if our zero-knowledge holds.

#include "include/zkp_auth_client.h"
#include "include/zkp_verifier.h"
#include <iostream>
#include <vector>
#include <thread>

using namespace std;

/**
 * @brief Simulates the Trusted Setup.
 * "We need to generate the keys. Please, no one look at the random numbers."
 */
ZKPSystemKeys setup_zkp_system() {
    cout << "\n=======================================================" << endl;
    cout << "          🛡️ ZKP TRUSTED SETUP IN PROGRESS 🛡️" << endl;
    cout << "=======================================================" << endl;
    ZKPSystemKeys keys;
    // Keys are succinct, but still need some size.
    keys.proving_key.resize(5000);
    keys.verification_key.resize(128);
    cout << "Setup complete. Keys are ready to go. The fate of privacy rests on this." << endl;
    cout << "=======================================================" << endl;
    return keys;
}

int main() {
    // 1. SETUP PHASE
    ZKPSystemKeys system_keys = setup_zkp_system();

    // The good data (Prover knows the secret)
    const string CORRECT_PRIVATE_KEY = "The_one_true_secret_key_12345";
    const string PUBLIC_USER_ID = "alice_zkp_user";
    const string VALID_TX_DATA = "send 50 ETH to 0xBobAddress at 2025-11-22";

    // The bad data (Prover messes up the secret)
    const string INCORRECT_PRIVATE_KEY = "I_forgot_my_password_oops";
    const string INVALID_TX_DATA = "send -100 ETH to 0xHackerAddress";


    // 2. INITIALIZE CLIENT AND SERVER
    cout << "\n=======================================================" << endl;
    cout << "             🚀 ZKP SDK DEMO START 🚀" << endl;
    cout << "=======================================================" << endl;

    // Client (Prover) - needs the keys to generate proofs
    ZKPAuthClient client(system_keys);

    // Server (Verifier) - also needs the keys to verify proofs
    ZKPVerifier server(system_keys);


    // -------------------------------------------------------------
    // SCENARIO 1: SUCCESSFUL AUTHENTICATION
    // -------------------------------------------------------------
    cout << "\n\n=== SCENARIO 1: Successful Auth Proof (Prover knows secret) ===" << endl;

    // Client generates proof with correct key
    ZKPProof success_auth_proof = client.generate_auth_proof(CORRECT_PRIVATE_KEY, PUBLIC_USER_ID);

    // Server verifies the proof
    bool auth_success = server.verify_auth_proof(success_auth_proof, PUBLIC_USER_ID);

    cout << "\nFINAL RESULT (Auth Success): " << (auth_success ? "👍 Authorized!" : "👎 Denied!") << endl;

    // -------------------------------------------------------------
    // SCENARIO 2: FAILED AUTHENTICATION
    // -------------------------------------------------------------
    cout << "\n\n=== SCENARIO 2: Failed Auth Proof (Prover forgets secret) ===" << endl;

    // Client generates proof with incorrect key
    ZKPProof failed_auth_proof = client.generate_auth_proof(INCORRECT_PRIVATE_KEY, PUBLIC_USER_ID);

    // Server verifies the proof
    bool auth_fail = server.verify_auth_proof(failed_auth_proof, PUBLIC_USER_ID);

    cout << "\nFINAL RESULT (Auth Failure): " << (auth_fail ? "👍 Authorized! (This is bad.)" : "👎 Denied! (As expected.)") << endl;


    // -------------------------------------------------------------
    // SCENARIO 3: SUCCESSFUL TRANSACTION AUTHORIZATION
    // -------------------------------------------------------------
    cout << "\n\n=== SCENARIO 3: Successful Transaction Proof ===" << endl;

    // Client generates proof with correct key and valid transaction data
    ZKPProof success_tx_proof = client.generate_transaction_proof(CORRECT_PRIVATE_KEY, VALID_TX_DATA);

    // Server verifies the proof
    bool tx_success = server.verify_transaction_proof(success_tx_proof, VALID_TX_DATA);

    cout << "\nFINAL RESULT (Tx Success): " << (tx_success ? "💰 Transaction Authorized! Woohoo!" : "🛑 Transaction Denied. Sad.") << endl;

    cout << "\n=======================================================" << endl;
    cout << "             ✅ ZKP SDK DEMO END ✅" << endl;
    cout << "=======================================================" << endl;


    return 0;
}