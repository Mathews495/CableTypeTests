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
    Response create(const CableType& cable) 
    {
        return http_.post(BASE_URL + ENDPOINT, cable.toJson());
    }

    // POST with raw text — used for negative tests
    // (e.g. sending broken JSON on purpose)
    Response createRaw(const std::string& rawBody) 
    {
        return http_.post(BASE_URL + ENDPOINT, rawBody);
    }

    // GET /cable/type/{id} — fetch one cable type by its id
    Response getById(const std::string& id) 
    {
        return http_.get(BASE_URL + ENDPOINT + "/" + id);
    }

    // GET /cable/?limit=value
    Response getList(int limit) 
    {
        const std::string url = BASE_URL
                              + ENDPOINT
                              + "/?limit="
                              + std::to_string(limit);
 
        return http_.get(url);
    }

    // PUT /cable/type/{id} — update an existing cable type
    Response update(const std::string& id, const CableType& cable) 
    {
        return http_.put(BASE_URL + ENDPOINT + "/" + id, cable.toJson());
    }

    // DELETE /cable/type/{id} — delete a cable type
    Response remove(const std::string& id) 
    {
        return http_.del(BASE_URL + ENDPOINT + "/" + id);
    }

private:
    MockHttp& http_;
};