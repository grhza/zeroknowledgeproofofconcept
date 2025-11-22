// zkp_auth_client.h
// The Prover side: "Don't trust me, verify me (without seeing my stuff)."
#ifndef ZKP_AUTH_CLIENT_H
#define ZKP_AUTH_CLIENT_H

#include "zkp_types.h"
#include <string>
#include <vector>

class ZKPAuthClient {
    ZKPSystemKeys keys;

    // The private function that talks to the (simulated) heavy-duty crypto library.
    // This is the "One Does Not Simply Generate a Proof" part.
    static ZKPProof zksnark_generate_proof(
        const std::string& private_input,
        const std::vector<std::string>& public_inputs,
        const ZKPSystemKeys& k
    );

public:
    /**
     * @brief Constructor. Give me the keys, I need to prove things.
     */
    explicit ZKPAuthClient(const ZKPSystemKeys& k);

    /**
     * @brief Generates a Proof of Knowledge for authentication.
     * Proof: "I know the key to this user ID."
     */
    ZKPProof generate_auth_proof(
        const std::string& private_key_secret,
        const std::string& public_user_id
    ) const;

    /**
     * @brief Generates a Proof of Transaction Authorization.
     * Proof: "I'm the owner AND this transaction is valid, confirmed, and greenlit."
     */
    ZKPProof generate_transaction_proof(
        const std::string& private_key_secret,
        const std::string& transaction_data
    ) const;
};
#endif // ZKP_AUTH_CLIENT_H
