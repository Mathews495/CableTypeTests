// ═══════════════════════════════════════════════════════════
//  Basic integration tests for POST /cable/type
//
//  We start with just 3 tests:
//    TEST 1 — happy path:  valid cable → 201
//    TEST 2 — validation:  empty identifier → 400
//    TEST 3 — validation:  zero conductors → 400
//
//  Each test follows the same 3-step pattern:
//    STEP 1 — ARRANGE  (set up the mock reply and input data)
//    STEP 2 — ACT      (call the client method)
//    STEP 3 — ASSERT   (check the result)
// ═══════════════════════════════════════════════════════════

#include <catch2/catch_test_macros.hpp>
#include "MockHttp.hpp"
#include "CableType.hpp"
#include "CableTypeClient.hpp"

// ───────────────────────────────────────────────────────────
// TEST 1 — Happy path
//
// When we POST a valid CableType,
// the server should reply with 201 Created.
// ───────────────────────────────────────────────────────────
TEST_CASE("POST valid CableType returns 200") {

    // STEP 1 — ARRANGE
    MockHttp       mock;
    CableTypeClient client(mock);

    // Tell the mock: when someone POSTs to /cable/type,
    // reply with 201 and an id in the body.
    mock.willReturn(
        "http://reelsense.io/cable/type",
        200,
        R"({ "id": "CT-NEW-001", "identifier": "CT-XLPE-3x240" })"
    );

    CableType cable = validCableType(); // use the ready-made valid cable

    // STEP 2 — ACT
    Response result = client.create(cable);

    // STEP 3 — ASSERT
    CHECK( result.status == 200 );
}

// ───────────────────────────────────────────────────────────
// TEST 2 — Empty identifier is rejected
//
// When the identifier field is blank,
// the server should reply with 400 Bad Request.
// ───────────────────────────────────────────────────────────
TEST_CASE("POST with empty identifier returns 400") {

    // STEP 1 — ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    // The mock simulates what the real server would reply
    // when it detects a missing identifier.
    mock.willReturn(
        "http://reelsense.io/cable/type",
        400,
        R"({ "error": "identifier is required" })"
    );

    CableType cable   = validCableType();
    cable.identifier  = "";              // ← the bad value we're testing

    // STEP 2 — ACT
    Response result = client.create(cable);

    // STEP 3 — ASSERT
    CHECK( result.status == 400 );
}

// ───────────────────────────────────────────────────────────
// TEST 3 — Zero conductors is rejected
//
// A cable must have at least 1 conductor.
// Sending 0 should return 400.
// ───────────────────────────────────────────────────────────
TEST_CASE("POST with zero conductors returns 400") {

    // STEP 1 — ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "http://reelsense.io/cable/type",
        400,
        R"({ "error": "conductors must be greater than 0" })"
    );

    CableType cable  = validCableType();
    cable.conductors = 0;                // ← the bad value we're testing

    // STEP 2 — ACT
    Response result = client.create(cable);

    // STEP 3 — ASSERT
    CHECK( result.status == 400 );
}