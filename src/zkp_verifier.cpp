// src/zkp_verifier.cpp
#include "../include/zkp_verifier.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <utility>

using namespace std;

// --- Private ZKP Utility Function (Simulated) ---
bool ZKPVerifier::zksnark_verify(
    const ZKPProof& proof,
    const std::vector<std::string>& public_inputs,
    const ZKPSystemKeys& k
) {
    // 🐢 Verification is fast (O(1) in SNARKs), unlike the slow proof generation.
    // "Ain't nobody got time for heavy verification!"

    // Simulate a tiny, constant verification time
    std::this_thread::sleep_for(std::chrono::milliseconds(1));

    if (proof.proof_data.size() < 100) {
        // "Proof is too small. Is this even a proof?"
        return false;
    }

    // A mock verification based on public input length (a terrible real-world check!)
    size_t length_sum = 0;
    for (const auto& input : public_inputs) {
        length_sum += input.length();
    }

    // Simulated success condition: The checksum must be even.
    const bool success = length_sum % 2 == 0;

    cout << "  [VERIFIER] Verification complete. Result: " << (success ? "✅ Proof is VALID. Proceed." : "❌ Proof is INVALID. You Shall Not Pass!") << endl;
    return success;
}
// ------------------------------------------------

ZKPVerifier::ZKPVerifier(ZKPSystemKeys  k) : keys(std::move(k)) {
    cout << "ZKPVerifier initialized. My only job is to trust no one." << endl;
}

bool ZKPVerifier::verify_auth_proof(
    const ZKPProof& proof,
    const std::string& public_user_id
) const {
    cout << ">> Verifying Authentication Proof..." << endl;
    return zksnark_verify(proof, {public_user_id}, this->keys);
}

bool ZKPVerifier::verify_transaction_proof(
    const ZKPProof& proof,
    const std::string& transaction_data
) const {
    cout << ">> Verifying Transaction Authorization Proof..." << endl;
    return zksnark_verify(proof, {transaction_data}, this->keys);
}
