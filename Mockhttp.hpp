#pragma once
#include <string>
#include <map>
#include <functional>

// ─────────────────────────────────────────────
// A "Response" is just two things:
//   • a status code (200, 201, 400, …)
//   • a body string (JSON text)
// ─────────────────────────────────────────────
struct Response {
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
    void willReturn(const std::string& url, int status, const std::string& body) {
        replies_[url] = { status, body };
    }

    // Simulate a POST request.
    // Saves what was sent, then returns the registered reply.
    Response post(const std::string& url, const std::string& body) {
        lastUrl_  = url;
        lastBody_ = body;
        callCount_++;

        // If we have a reply registered for this url, return it.
        // Otherwise return a generic 404.
        if (replies_.count(url))
            return replies_[url];

        return { 404, "{\"error\":\"No reply registered for " + url + "\"}" };
    }

    // ── Inspection helpers ─────────────────────
    // Check what the last call sent
    std::string lastUrl()   const { return lastUrl_; }
    std::string lastBody()  const { return lastBody_; }
    int         callCount() const { return callCount_; }

    // Reset between tests
    void reset() {
        lastUrl_ = lastBody_ = "";
        callCount_ = 0;
        replies_.clear();
    }

private:
    std::map<std::string, Response> replies_;
    std::string lastUrl_;
    std::string lastBody_;
    int         callCount_ = 0;
};