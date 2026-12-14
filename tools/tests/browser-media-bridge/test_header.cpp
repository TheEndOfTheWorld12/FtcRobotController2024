// Extracts the REAL HeaderValue / ToLowerCopyAscii / TrimAscii / StartsWith out
// of the mod source (no copying) and exercises the Origin boundary natively.
#include <string>
#include <algorithm>
#include <cstring>
#include <cctype>
#include <cstdio>
#include "extracted.inc"

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) { printf("FAIL: %s\n", what); failures++; }
    else     { printf("ok:   %s\n", what); }
}

// The mod's own acceptance rule, applied to whatever HeaderValue returns.
static bool originAccepted(const std::string& request) {
    const std::string origin = ToLowerCopyAscii(HeaderValue(request, "origin:"));
    return origin.empty() ||
           StartsWith(origin, "chrome-extension://") ||
           StartsWith(origin, "moz-extension://") ||
           StartsWith(origin, "safari-web-extension://") ||
           StartsWith(origin, "ms-browser-extension://");
}

int main() {
    // What Chrome actually sends for an extension holding host permissions:
    // no Origin at all. Must be accepted, or the real extension is locked out.
    check(originAccepted(
        "GET / HTTP/1.1\r\nHost: 127.0.0.1:49872\r\n"
        "Upgrade: websocket\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n\r\n"),
        "no Origin header is accepted (Chrome omits it for an extension)");

    // An extension origin, and the header name in the casing Chrome uses.
    check(originAccepted(
        "GET / HTTP/1.1\r\nOrigin: chrome-extension://abcdefghijklmnop\r\n\r\n"),
        "chrome-extension:// origin is accepted");
    check(originAccepted(
        "GET / HTTP/1.1\r\nORIGIN: moz-extension://abc\r\n\r\n"),
        "header name match is case-insensitive");

    // Ordinary pages.
    check(!originAccepted(
        "GET / HTTP/1.1\r\nOrigin: https://evil.example\r\n\r\n"),
        "https:// page origin is refused");
    check(!originAccepted(
        "GET / HTTP/1.1\r\nOrigin: http://localhost:3000\r\n\r\n"),
        "http://localhost page origin is refused");

    // A sandboxed iframe serialises its opaque origin to the literal "null".
    check(!originAccepted("GET / HTTP/1.1\r\nOrigin: null\r\n\r\n"),
        "literal \"null\" origin is refused (sandboxed iframe)");

    // THE BUG. A page picks the request line; an unanchored search reads it.
    check(!originAccepted(
        "GET /?origin:chrome-extension://x HTTP/1.1\r\n"
        "Host: 127.0.0.1:49872\r\nOrigin: https://evil.example\r\n\r\n"),
        "fake origin in the query string does not override the real header");

    // Same trick with the path rather than the query.
    check(!originAccepted(
        "GET /origin:chrome-extension://x HTTP/1.1\r\n"
        "Origin: https://evil.example\r\n\r\n"),
        "fake origin in the path does not override the real header");

    // And with no real Origin header present at all, the forged request-line
    // text must not become one. (Absent Origin is accepted anyway, so this
    // checks the value is not read, not the verdict.)
    check(HeaderValue("GET /?origin:chrome-extension://x HTTP/1.1\r\n"
                      "Host: 127.0.0.1\r\n\r\n", "origin:").empty(),
          "request-line text is never returned as a header value");

    // Another header's VALUE must not be mistaken for the Origin header.
    check(!originAccepted(
        "GET / HTTP/1.1\r\nSec-WebSocket-Protocol: x-origin:chrome-extension://x\r\n"
        "Origin: https://evil.example\r\n\r\n"),
        "a lookalike inside another header's value is not matched");

    // The first header line (immediately after the request line) is reachable.
    check(HeaderValue("GET / HTTP/1.1\r\nSec-WebSocket-Key: abc123\r\n\r\n",
                      "sec-websocket-key:") == "abc123",
          "the first header line is still found");
    // As is the last one before the blank line.
    check(HeaderValue("GET / HTTP/1.1\r\nHost: h\r\nSec-WebSocket-Key: zz\r\n\r\n",
                      "sec-websocket-key:") == "zz",
          "the last header line is still found");
    // Values are returned in their original case, trimmed.
    check(HeaderValue("GET / HTTP/1.1\r\nOrigin:   CHROME-Extension://AbC  \r\n\r\n",
                      "origin:") == "CHROME-Extension://AbC",
          "value keeps its original case and is trimmed");
    // A missing header is empty, not a match on something else.
    check(HeaderValue("GET / HTTP/1.1\r\nHost: h\r\n\r\n", "origin:").empty(),
          "a missing header returns empty");

    printf(failures ? "\n%d FAILED\n" : "\nall passed\n", failures);
    return failures != 0;
}
