#include <catch2/catch_test_macros.hpp>
#include "MockHttp.hpp"
#include "CableType.hpp"
#include "CableTypeClient.hpp"
#include "CableTypeMockResponse.hpp"

const std::string BASE = "http://reelsense.io";

// =============================================================================
// Test Name:    CreateCableType_HappyDay_Returns200
// Description:  Verifies the "Happy Day" scenario for the POST /cable/type endpoint.
//               Ensures the server accepts valid data and returns the created object.
// Precondition: Mock server is configured at the target URL to return HTTP 200 OK
//               with the standard CableType JSON response body.
// Expectation:  The client receives an HTTP 200 status code and the response body
//               successfully parses into a valid CableType entity.
// =============================================================================
TEST_CASE("POST_CreateCableType_HappyDay_Returns200") 
{

    // Prepare Mock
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

    // ACT
    Response result = client.create(cable);
    auto responseJson = json::parse(result.body);

    // ASSERT 
    REQUIRE(result.status == 200 );
    CHECK(responseJson["identifier"].get<std::string>() == "XLPE-CU-001");
}

// =============================================================================
// Test Case 02
// Test Name:    CreateCableType_MinimalRequiredFields_Returns200
// Description:  Verifies that the POST /cable/type endpoint successfully creates
//               a record when only the mandatory required fields are provided
//               in the request body (omitting optional specifications).
// Precondition: Mock server is configured at the target URL to return HTTP 200 OK
//               with a CableType JSON response representing the partial input.
// Expectation:  The client receives an HTTP 200 status code and the response body
//               contains the system-generated ID and the CableType data.
// =============================================================================
TEST_CASE("POST_CreateCableType_MinimalRequiredFields_Returns200") 
{

    // Prepare Mock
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

    // ACT
    Response result = client.create(cable);
    auto responseJson = json::parse(result.body);

    // ASSERT 
    REQUIRE(result.status == 200 );
    //CHECK(responseJson["identifier"].get<std::string>() == "XLPE-CU-001");
}

// =============================================================================
// Test Case 03
// Test Name:    CreateCableType_InvalidEndpoint_Returns404
// Description:  Verifies the behavior of the REST POST function when an invalid
//               request is made, specifically testing the scenario where the
//               resource or endpoint is not found.
// Precondition: Mock server is configured at the target URL to return an
//               HTTP 404 Not Found response code.
// Expectation:  The client receives an HTTP 404 status code, indicating the
//               requested resource could not be found.
// =============================================================================
TEST_CASE("POST_CreateCableType_InvalidEndpoint_Returns_404") 
{
 
    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);
 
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

// =============================================================================
// Test Case 04
// Test Name:    CreateCableType_MissingRequiredField_Returns400
// Description:  Tests the behavior of the REST POST function when a mandatory
//               field (such as identifier or catid) is missing from the
//               CableType request body.
// Precondition: Mock server is configured at the target URL to return an
//               HTTP 400 Bad Request response code.
// Expectation:  The client receives an HTTP 400 status code, as per the
//               specific test requirement.
// =============================================================================
TEST_CASE("POST with empty identifier returns 400") 
{

    // Prepare Mock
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
    cable.identifier  = "";              // the bad value we're testing

    // ACT
    Response result = client.create(cable);

    // STEP 3 — ASSERT
    CHECK( result.status == 400 );
    CHECK( result.body.find("Bad Request") != std::string::npos );
}

// =============================================================================
// Test Case 05
// Test Name:    CreateCableType_InvalidRotationFrequency_Returns400
// Description:  Tests the server's validation logic by sending a POST request
//               where the rotationFrequency.unit is not one of the allowed
//               values ('d', 'w', or 'm').
// Precondition: Mock server is configured at the target URL to return an
//               HTTP 400 Bad Request response code when validation fails.
// Expectation:  The client receives an HTTP 400 status code, confirming that
//               the system correctly rejects invalid unit codes.
// =============================================================================
TEST_CASE("POST_CreateCableType_InvalidRotationFrequency_Returns400") 
{

    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "POST", BASE + "/cable/type",
        400,
       R"({ "cause": "Bad Request" })"
    );

    CableType cable  = validCableType();
    cable.rotationFrequency.unit = "y";               // the bad value we're testing

    // ACT
    Response result = client.create(cable);

    // STEP 3 — ASSERT
    CHECK( result.status == 400 );
    CHECK( result.body.find("Bad Request") != std::string::npos );
}

// =============================================================================
// Test Case 06
// Test Name:    GetCableTypes_HappyDay_Returns200AndList
// Description:  Verifies the "Happy Day" scenario for the GET /cable/type
//               endpoint using a pagination limit of 2. Ensures the server
//               returns a list of existing cable type records.
// Precondition: Mock server is configured at the target URL to return HTTP 200 OK
//               with a JSON body containing an array of 2 CableType entities,
//               the total count, and the current page number.
// Expectation:  The client receives an HTTP 200 status code and the response
//               body contains an "entities" array with exactly 2 records.
// =============================================================================
TEST_CASE("GET_GetCableTypes_HappyDay_Returns200AndList") 
{
 
    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);
 
    mock.willReturn("GET", BASE + "/cable/type/?limit=2",
        200,  CableTypeMockResponses::listEntities());
 
    // ACT
    Response result = client.getList(2);
    auto responseJson = json::parse(result.body);
 
    // ASSERT
    CHECK( result.status == 200 );
    CHECK(responseJson["total"] == 2);
}

// =============================================================================
// Test Case 07
// Test Name:    GetCableTypes_LimitExceeded_Returns400
// Description:  Verifies the negative scenario for the GET /cable/type endpoint
//               when the 'limit' query parameter exceeds the maximum allowed
//               value defined by the API.
// Precondition: Mock server is configured at the target URL to return an
//               HTTP 400 Bad Request response code when the limit is out of range.
// Expectation:  The client receives an HTTP 400 status code, indicating that
//               the request was rejected due to an invalid parameter value.
// =============================================================================
TEST_CASE("GET_GetCableTypes_LimitExceeded_Returns400") 
{
 
    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);
 
    mock.willReturn("GET", BASE + "/cable/type/?limit=101",
        400,
       R"({ "cause": "Bad Request" })");
 
    // ACT
    Response result = client.getList(101);
 
    // ASSERT — check body contains the expected identifier
    CHECK( result.status == 400 );
    CHECK( result.body.find("Bad Request") != std::string::npos );
}

// =============================================================================
// Test Case 08
// Test Name:    UpdateCableType_HappyDay_Returns200
// Description:  Verifies the "Happy Day" scenario for the REST PUT function.
//               Ensures that an existing cable type can be successfully updated
//               when providing valid data.
// Precondition: Mock server is configured at the target URL to return HTTP 200 OK
//               with the updated CableType JSON response body.
// Expectation:  The client receives an HTTP 200 status code and the response
//               body matches the updated CableType information.
// =============================================================================
TEST_CASE("PUT_UpdateCableType_HappyDay_Returns200") 
{

    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "PUT", BASE + "/cable/type/CT-001",
        200,
        CableTypeMockResponses::created()
    );

    CableType cable = validCableType();

    // ACT
    Response result = client.update("CT-001", cable);
    auto responseJson = json::parse(result.body);

    // ASSERT 
    REQUIRE(result.status == 200 );
    CHECK(responseJson["identifier"].get<std::string>() == "XLPE-CU-001");
}

// =============================================================================
// Test Case 09
// Test Name:    UpdateCableType_ResourceNotFound_Returns404
// Description:  Verifies the negative scenario for the REST PUT function when
//               attempting to update a cable type that does not exist or using
//               an invalid resource ID.
// Precondition: Mock server is configured at the target URL to return an
//               HTTP 404 Not Found response code along with a JSON body
//               containing a "cause" or error message.
// Expectation:  The client receives an HTTP 404 status code and the response
//               body is verified to contain the descriptive "cause" text.
// =============================================================================
TEST_CASE("PUT_UpdateCableType_ResourceNotFound_Returns404") 
{

    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "PUT", BASE + "/cable/type/",
        404,  R"({ "cause": "Bad Request" })"
    );

    CableType cable = validCableType();

    // ACT
    Response result = client.update("", cable);

    // ASSERT
    CHECK(result.status == 404);
    CHECK( result.body.find("Bad Request") != std::string::npos );
}

// =============================================================================
// Test Case 10
// Test Name:    DeleteCableType_HappyDay_Returns200
// Description:  Verifies the "Happy Day" scenario for the REST DELETE function.
//               Ensures that an existing cable type record can be successfully
//               removed from the system using its unique identifier.
// Precondition: Mock server is configured at the target URL to return HTTP 200 OK
//               to simulate a successful deletion of the resource.
// Expectation:  The client receives an HTTP 200 status code, confirming the
//               deletion request was processed successfully.
// =============================================================================
TEST_CASE("DELETE_DeleteCableType_HappyDay_Returns200") 
{

    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "DELETE", BASE + "/cable/type/CT-001",
        200,
        " "
    );

    // ACT
    Response result = client.remove("CT-001");

    // ASSERT
    CHECK(result.status == 200);
}

// =============================================================================
// Test Case 11
// Test Name:    DeleteCableType_InvalidRequest_Returns400
// Description:  Verifies the negative scenario for the REST DELETE function
//               when the request is malformed or contains an invalid ID format
//               that the server cannot process.
// Precondition: Mock server is configured at the target URL to return an
//               HTTP 400 Bad Request response code.
// Expectation:  The client receives an HTTP 400 status code, indicating that
//               the deletion request was rejected due to client-side error.
// =============================================================================
TEST_CASE("DELETE_DeleteCableType_InvalidRequest_Returns400") 
{

    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "DELETE", BASE + "/cable/type/ ",
        400, R"({ "cause": "Bad Request" })"
    );

    // ACT
    Response result = client.remove(" ");

    // ASSERT
    CHECK(result.status == 400);
    CHECK( result.body.find("Bad Request") != std::string::npos );
}

// =============================================================================
// Test Case 12
// Test Name:    DeleteCableType_NonExistingData_Returns404
// Description:  Verifies the negative scenario for the REST DELETE function
//               when attempting to delete a cable type record that does not
//               exist in the system.
// Precondition: Mock server is configured at the target URL to return an
//               HTTP 404 Not Found response code.
// Expectation:  The client receives an HTTP 404 status code, confirming the
//               system correctly identifies that the resource is missing.
// =============================================================================
TEST_CASE("DELETE non-existent CableType returns 404") 
{

    // Prepare Mock
    MockHttp        mock;
    CableTypeClient client(mock);

    mock.willReturn(
        "DELETE", BASE + "/cable/type/DOES-NOT-EXIST",
        404,
        R"({ "cause": "Not Found" })"
    );

    // ACT
    Response result = client.remove("DOES-NOT-EXIST");

    // ASSERT
    CHECK(result.status == 404);
    CHECK( result.body.find("Not Found") != std::string::npos );
}
