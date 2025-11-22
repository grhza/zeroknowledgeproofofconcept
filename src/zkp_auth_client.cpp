// src/zkp_auth_client.cpp
#include "../include/zkp_auth_client.h"
#include <iostream>
#include <numeric>

using namespace std;

// --- Private ZKP Utility Function (Simulated) ---
ZKPProof ZKPAuthClient::zksnark_generate_proof(
    const std::string& private_input,
    const std::vector<std::string>& public_inputs,
    const ZKPSystemKeys& k
) {
    // 💀 This is where the real math happens. We're just mocking it.
    cout << "  [PROVER] Generating proof... Hold my beer, I'm calculating elliptic curves." << endl;

    // The proof is succinct, its size shouldn't depend heavily on the inputs!
    constexpr size_t proof_size = 128; // Small, because ZK-SNARKs are *succinct*.

    ZKPProof proof;
    proof.proof_data.resize(proof_size);

    // Simulate some entropy based on the secret.
    const auto initial_value = static_cast<unsigned char>(private_input.length() % 256);
    std::iota(proof.proof_data.begin(), proof.proof_data.end(), initial_value);

    cout << "  [PROVER] Proof generated. Proof size is " << proof_size << " bytes. That's all, folks!" << endl;
    return proof;
}
// ------------------------------------------------

ZKPAuthClient::ZKPAuthClient(const ZKPSystemKeys& k) : keys(k) {
    cout << "ZKPAuthClient initialized. Time to prove stuff and keep secrets." << endl;
}

ZKPProof ZKPAuthClient::generate_auth_proof(
    const std::string& private_key_secret,
    const std::string& public_user_id
) const {
    cout << ">> Generating Auth Proof for User: " << public_user_id << endl;
    // Private input = the secret (the "What if I told you..." moment)
    return zksnark_generate_proof(
        private_key_secret,
        {public_user_id},
        this->keys
    );
}

ZKPProof ZKPAuthClient::generate_transaction_proof(
    const std::string& private_key_secret,
    const std::string& transaction_data
) const {
    cout << ">> Generating Tx Proof for: " << transaction_data.substr(0, 20) << "..." << endl;
    // Private input = the secret. Public inputs = the transaction details.
    return zksnark_generate_proof(
        private_key_secret,
        {transaction_data},
        this->keys
    );
}
