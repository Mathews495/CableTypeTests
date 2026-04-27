#pragma once
#include <string>
#include <map>
#include <functional>

// ─────────────────────────────────────────────
// A "Response" is just two things:
//   • a status code (200, 201, 400, …)
//   • a body string (JSON text)
// ─────────────────────────────────────────────
struct Response 
{
    int         status;
    std::string body;
};

// ─────────────────────────────────────────────
// MockHttp pretends to be a real HTTP server.
//
// You tell it: "when someone POSTs to /cable/type,
//              reply with this status and body."
//
// It also remembers every request so you can
// check what was sent.
// ─────────────────────────────────────────────
class MockHttp {
public:

    // Register a fixed reply for a URL
    // Example:
    //   mock.willReturn("/cable/type", 201, "{\"id\":\"123\"}");
    void willReturn(const std::string& method, const std::string& url, int status, const std::string& body) 
    {
        replies_[method + " " + url] = { status, body };
    }

    // Simulate a POST request.
    // Saves what was sent, then returns the registered reply.
    Response post(const std::string& url, const std::string& body) 
    {
        lastMethod_ = "POST";
        lastUrl_  = url;
        lastBody_ = body;
        callCount_++;

        // If we have a reply registered for this url, return it.
        // Otherwise return a generic 404.
        const std::string key = "POST " + url;
        if (replies_.count(key))
            return replies_[key];

        return { 404, "{\"error\":\"No reply registered for " + url + "\"}" };
    }

    // Simulate a GET request.
    // GET has no body — just a URL.
    Response get(const std::string& url) 
    {
        lastMethod_ = "GET";
        lastUrl_    = url;
        lastBody_   = "";       // GET sends no body
        callCount_++;
 
        const std::string key = "GET " + url;
        if (replies_.count(key))
            return replies_[key];
 
        return { 404, "{\"error\":\"No reply for GET " + url + "\"}" };
    }

    // Simulate a PUT request.
    Response put(const std::string& url, const std::string& body) 
    {
        lastMethod_ = "PUT";
        lastUrl_    = url;
        lastBody_   = body;
        callCount_++;

        const std::string key = "PUT " + url;
        if (replies_.count(key))
            return replies_[key];

        return { 404, "{\"error\":\"No reply for PUT " + url + "\"}" };
    }

    // Simulate a DELETE request.
    Response del(const std::string& url) 
    {
        lastMethod_ = "DELETE";
        lastUrl_    = url;
        lastBody_   = "";   // DELETE usually has no body
        callCount_++;

        const std::string key = "DELETE " + url;
        if (replies_.count(key))
            return replies_[key];

        return { 404, "{\"error\":\"No reply for DELETE " + url + "\"}" };
    }

    // ── Inspection helpers ─────────────────────
    // Check what the last call sent
    std::string lastMethod() const { return lastMethod_; }
    std::string lastUrl()   const { return lastUrl_; }
    std::string lastBody()  const { return lastBody_; }
    int         callCount() const { return callCount_; }

    // Reset between tests
    void reset() 
    {
        lastMethod_ = lastUrl_ = lastBody_ = "";
        callCount_ = 0;
        replies_.clear();
    }

private:
    std::map<std::string, Response> replies_;
    std::string lastMethod_;
    std::string lastUrl_;
    std::string lastBody_;
    int         callCount_ = 0;
};