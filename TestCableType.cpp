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
#include "CableTypeMockResponse.hpp"

const std::string BASE = "http://reelsense.io";

// ───────────────────────────────────────────────────────────
// TEST 1 — Happy path with all valid fields
//
// When we POST a valid CableType,
// the server should reply with 200 Created.
// ───────────────────────────────────────────────────────────
TEST_CASE("POST valid CableType returns 200") 
{

    // STEP 1 — ARRANGE
    MockHttp       mock;
    CableTypeClient client(mock);

    // Tell the mock: when someone POSTs to /cable/type,
    // reply with 200 and an id in the body.
    mock.willReturn(
        "POST", BASE + "/cable/type",
        200,
        CableTypeMockResponses::created()
    );

    CableType cable = validLimitedCableType(); // use the ready-made valid cable

    // STEP 2 — ACT
    Response result = client.create(cable);
    auto responseJson = json::parse(result.body);

    // STEP 3 — ASSERT 
    REQUIRE(result.status == 200 );
    CHECK(responseJson["identifier"].get<std::string>() == "XLPE-CU-001");
}

// ───────────────────────────────────────────────────────────
// TEST 2 — Happy path With only required field
//
// When we POST a valid CableType,
// the server should reply with 200 Created.
// ───────────────────────────────────────────────────────────
TEST_CASE("POST valid CableType returns 200 only required field") 
{

    // STEP 1 — ARRANGE
    MockHttp       mock;
    CableTypeClient client(mock);

    // Tell the mock: when someone POSTs to /cable/type,
    // reply with 200 and an id in the body.
    mock.willReturn(
        "POST", BASE + "/cable/type",
        200,
        CableTypeMockResponses::createdLimited()
    );

    CableType cable = validLimitedCableType(); // use the ready-made valid cable

    // STEP 2 — ACT
    Response result = client.create(cable);
    auto responseJson = json::parse(result.body);

    // STEP 3 — ASSERT 
    REQUIRE(result.status == 200 );
    //CHECK(responseJson["identifier"].get<std::string>() == "XLPE-CU-001");
}

// ───────────────────────────────────────────────────────────
// TEST 3 — 
//
// 
// 
// ───────────────────────────────────────────────────────────
TEST_CASE("POST non-existent CableType returns 404") 
{
 
    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);
 
    // The server replies 404 when the id does not exist
    mock.willReturn(
        "POST", BASE + "/cable/type",
        0,
        " "
    );
 
    Response result = client.createRaw("NOT EXIST");
 
    // ASSERT
    //CHECK(result.status == 404 );
    //CHECK( result.body.find("Not Found") != std::string::npos );
    
}

// ───────────────────────────────────────────────────────────
// TEST 3 — Empty identifier is rejected
//
// When the identifier field is blank,
// the server should reply with 400 Bad Request.
// ───────────────────────────────────────────────────────────
TEST_CASE("POST with empty identifier returns 400") 
{

    // STEP 1 — ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    // The mock simulates what the real server would reply
    // when it detects a missing identifier.
    mock.willReturn(
        "POST", BASE + "/cable/type",
        400,
        R"({ "cause": "Bad Request" })"
    );

    CableType cable   = validCableType();
    cable.identifier  = "";              // ← the bad value we're testing

    // STEP 2 — ACT
    Response result = client.create(cable);

    // STEP 3 — ASSERT
    CHECK( result.status == 400 );
    CHECK( result.body.find("Bad Request") != std::string::npos );
}

// ───────────────────────────────────────────────────────────
// TEST 4 — POST rotationFrequency.unit bad value
//
// 
// 
// ───────────────────────────────────────────────────────────
TEST_CASE("POST with zero conductors returns 400") 
{

    // STEP 1 — ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "POST", BASE + "/cable/type",
        400,
       R"({ "cause": "Bad Request" })"
    );

    CableType cable  = validCableType();
    cable.rotationFrequency.unit = "y";               // ← the bad value we're testing

    // STEP 2 — ACT
    Response result = client.create(cable);

    // STEP 3 — ASSERT
    CHECK( result.status == 400 );
    CHECK( result.body.find("Bad Request") != std::string::npos );
}

TEST_CASE("GET existing CableType returns 200") 
{
 
    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);
 
    // The server returns the cable when asked for CT-001
    mock.willReturn("GET", BASE + "/cable/type/CT-001",
        200, R"({
            "id"         : "CT-001",
            "identifier" : "CT-XLPE-3x240",
            "catid"      : "CAT-001",
            "conductors" : 3,
            "voltage"    : 11000.0
        })");
 
    // ACT
    Response result = client.getById("CT-001");
 
    // ASSERT
    CHECK( result.status == 200 );
}
 
TEST_CASE("GET returns the correct cable data in body") 
{
 
    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);
 
    mock.willReturn("GET", BASE + "/cable/type/CT-001",
        200, R"({ "id": "CT-001", "identifier": "CT-XLPE-3x240" })");
 
    // ACT
    Response result = client.getById("CT-001");
 
    // ASSERT — check body contains the expected identifier
    CHECK( result.status == 200 );
    CHECK( result.body.find("CT-XLPE-3x240") != std::string::npos );
}
 
TEST_CASE("GET uses the correct URL with the id") 
{
 
    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);
 
    mock.willReturn("GET", BASE + "/cable/type/CT-001",
        200, R"({ "id": "CT-001" })");
 
    // ACT
    client.getById("CT-001");
 
    // ASSERT — verify the client built the right URL
    CHECK( mock.lastMethod() == "GET" );
    CHECK( mock.lastUrl()    == BASE + "/cable/type/CT-001" );
}
 
TEST_CASE("GET non-existent CableType returns 404") 
{
 
    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);
 
    // The server replies 404 when the id does not exist
    mock.willReturn("GET", BASE + "/cable/type/DOES-NOT-EXIST",
        404, " ");
 
    // ACT
    Response result = client.getById("DOES-NOT-EXIST");
 
    // ASSERT
    CHECK( result.status == 404 );
    //CHECK( result.body.find("Not Found") != std::string::npos );
}
 
TEST_CASE("GET sends no request body") 
{
 
    // GET must never send a body — the server would reject it.
    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);
 
    mock.willReturn("GET", BASE + "/cable/type/CT-001",
        200, R"({ "id": "CT-001" })");
 
    // ACT
    client.getById("CT-001");
 
    // ASSERT — lastBody() must be empty for a GET
    CHECK( mock.lastBody() == "" );
}

TEST_CASE("PUT updates CableType and returns 200") 
{

    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "PUT", BASE + "/cable/type/CT-001",
        200,
        R"({ "id": "CT-001", "identifier": "UPDATED" })"
    );

    CableType cable = validCableType();
    cable.identifier = "UPDATED";

    // ACT
    Response result = client.update("CT-001", cable);

    // ASSERT
    CHECK(result.status == 200);
}

TEST_CASE("PUT uses correct URL and method") 
{

    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "PUT", BASE + "/cable/type/CT-001",
        200, "{}"
    );

    CableType cable = validCableType();

    // ACT
    client.update("CT-001", cable);

    // ASSERT
    CHECK(mock.lastMethod() == "PUT");
    CHECK(mock.lastUrl() == BASE + "/cable/type/CT-001");
}

TEST_CASE("DELETE removes CableType and returns 200") 
{

    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "DELETE", BASE + "/cable/type/CT-001",
        200,
        R"({ "message": "deleted" })"
    );

    // ACT
    Response result = client.remove("CT-001");

    // ASSERT
    CHECK(result.status == 200);
}

TEST_CASE("DELETE uses correct URL and sends no body") 
{

    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "DELETE", BASE + "/cable/type/CT-001",
        200, "{}"
    );

    // ACT
    client.remove("CT-001");

    // ASSERT
    CHECK(mock.lastMethod() == "DELETE");
    CHECK(mock.lastUrl() == BASE + "/cable/type/CT-001");
    CHECK(mock.lastBody() == "");
}

TEST_CASE("DELETE non-existent CableType returns 404") 
{

    // ARRANGE
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "DELETE", BASE + "/cable/type/DOES-NOT-EXIST",
        404,
        R"({ "error": "not found" })"
    );

    // ACT
    Response result = client.remove("DOES-NOT-EXIST");

    // ASSERT
    CHECK(result.status == 404);
}
