// zkp_types.h
// Where data structures meet destiny.
#ifndef ZKP_TYPES_H
#define ZKP_TYPES_H

#include <string>
#include <vector>

// Forward declaration. This is where the real crypto magic lives (not implemented here, lol)
struct ZKPCircuitContext;

/**
 * @brief Represents the cryptographic proof.
 * "I know the secret, but you'll never know which one." - The Proof
 */
struct ZKPProof {
    std::vector<unsigned char> proof_data;
    [[nodiscard]] std::string to_string() const {
        // Serialization: Turning complex math into a string for the internet to see.
        return "Proof<Size=" + std::to_string(proof_data.size()) + ">: " +
               (proof_data.empty() ? "I have failed you." : "It is known.");
    }
};

/**
 * @brief Represents the ZKP system keys (Proving and Verification keys).
 * Generated via a "Trusted Setup." If the setup is compromised, we're all screwed.
 */
struct ZKPSystemKeys {
    std::vector<unsigned char> proving_key;    // For the Prover. Secret sauce ingredient.
    std::vector<unsigned char> verification_key; // For the Verifier. The final boss key.
};
#endif // ZKP_TYPES_H
