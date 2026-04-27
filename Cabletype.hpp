#pragma once
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// ─────────────────────────────────────────────
// CableType holds only the fields we care about
// for these basic tests.
// We will add more fields as tests grow.
// ─────────────────────────────────────────────
struct CableType {
    std::string identifier;   // e.g. "CT-XLPE-3x240"
    std::string catid;        // e.g. "CAT-001"
    int         conductors;   // number of conductors, e.g. 3
    double      voltage;      // e.g. 11000.0

    // Convert to JSON string — this is what gets sent in the POST body
    std::string toJson() const {
        json j;
        j["identifier"] = identifier;
        j["catid"]      = catid;
        j["conductors"] = conductors;
        j["voltage"]    = voltage;
        return j.dump();
    }
};

// ─────────────────────────────────────────────
// A ready-made valid CableType for tests.
// Use this as your starting point, then change
// only the field you want to test.
// ─────────────────────────────────────────────
inline CableType validCableType() {
    return CableType{
        .identifier = "CT-XLPE-3x240",
        .catid      = "CAT-001",
        .conductors = 3,
        .voltage    = 11000.0
    };
}