// zkp_verifier.h
// The Verifier side: "Show me the proof. Wait, I can't look at the secret."
#ifndef ZKP_VERIFIER_H
#define ZKP_VERIFIER_H

#include "zkp_types.h"
#include <string>
#include <vector>

class ZKPVerifier {
    ZKPSystemKeys keys;

    // The private function that checks the proof. It's O(1) in SNARKs.
    // "You are a winner. Not."
    static bool zksnark_verify(
        const ZKPProof& proof,
        const std::vector<std::string>& public_inputs,
        const ZKPSystemKeys& k
    );

public:
    /**
     * @brief Constructor. Needs the small Verification Key (V-Key).
     */
    explicit ZKPVerifier(ZKPSystemKeys  k);

    /**
     * @brief Verifies an authentication proof.
     * Verifier's job: "Is this proof fine? Yes/No. I don't need to know why."
     */
    [[nodiscard]] bool verify_auth_proof(
        const ZKPProof& proof,
        const std::string& public_user_id
    ) const;

    /**
     * @brief Verifies a transaction authorization proof.
     */
    [[nodiscard]] bool verify_transaction_proof(
        const ZKPProof& proof,
        const std::string& transaction_data
    ) const;
};
#endif // ZKP_VERIFIER_H
