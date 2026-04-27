#pragma once
#include "MockHttp.hpp"
#include "CableType.hpp"

// ─────────────────────────────────────────────
// CableTypeClient is the code that talks to the
// API. In production this would use real HTTP.
// In tests we inject the MockHttp so no real
// network is needed.
// ─────────────────────────────────────────────
class CableTypeClient {
public:
    const std::string BASE_URL = "http://reelsense.io";
    const std::string ENDPOINT = "/cable/type";

    // Inject the mock (or later, a real HTTP client)
    explicit CableTypeClient(MockHttp& http) : http_(http) {}

    // POST /cable/type — create a new cable type
    Response create(const CableType& cable) {
        return http_.post(BASE_URL + ENDPOINT, cable.toJson());
    }

    // POST with raw text — used for negative tests
    // (e.g. sending broken JSON on purpose)
    Response createRaw(const std::string& rawBody) {
        return http_.post(BASE_URL + ENDPOINT, rawBody);
    }

private:
    MockHttp& http_;
};