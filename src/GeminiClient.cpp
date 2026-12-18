#include "GeminiClient.hpp"
#include <array>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

std::size_t writeCallback(char* ptr, std::size_t size, std::size_t nmemb, void* userdata) {
    const std::size_t totalBytes = size * nmemb;
    auto* outBuffer = static_cast<std::string*>(userdata);
    outBuffer->append(ptr, totalBytes);
    return totalBytes;
}

std::string loadApiKeyFromEnv() {
    const char* rawKey = std::getenv("GEMINI_API_KEY");
    if (rawKey == nullptr || *rawKey == '\0') {
        throw std::runtime_error(
            "GEMINI_API_KEY environment variable is not set. "
            "Set it before requesting hints (e.g. export GEMINI_API_KEY=\"your_key\").");
    }
    return std::string(rawKey);
}

} // namespace

GeminiClient::GeminiClient(std::string model)
    : apiKey_(loadApiKeyFromEnv()), my_model(std::move(model)) {}


std::string GeminiClient::buildPrompt(const std::array<std::array<int, 9>, 9>& board,const std::array<std::array<bool, 9>, 9>& fixedCells) {
    std::ostringstream oss;

    oss << "You are a Sudoku tutor. Given a 9x9 Sudoku board "
        << "(0 = empty cell), give ONE short, focused hint (at most 1-2 sentences) "
        << "for the next logical step and briefly explain why, without spoiling the full solution.\n"
        << "Important: Cells marked as FIXED (F) are initial clues and CANNOT be changed or cleared; "
        << "only empty cells (0) or non-fixed cells may be modified.\n"
        << "Current board (value [F/E] where F = fixed, E = editable):\n";

    for (std::size_t r = 0; r < 9; ++r) {
        for (std::size_t c = 0; c < 9; ++c) {
            const char state = fixedCells[r][c] ? 'F' : 'E';
            oss << board[r][c] << '[' << state << ']';
            if (c + 1 < 9) {
                oss << ' ';
            }
        }
        oss << '\n';
    }

    return oss.str();
}

std::string GeminiClient::sendGenerateContentRequest(const std::string& prompt) const {
    CURL* curl = curl_easy_init();
    if (curl == nullptr) {
        throw std::runtime_error("Failed to initialize libcurl.");
    }

    const std::string url =
        "https://generativelanguage.googleapis.com/v1beta/models/" +
        my_model + ":generateContent";

    const nlohmann::json payload = {
        {"contents", nlohmann::json::array({
            {
                {"parts", nlohmann::json::array({
                    {{"text", prompt}}
                })}
            }
        })}
    };
    const std::string requestBody = payload.dump();

    std::string responseBody;
    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    const std::string apiKeyHeader = "x-goog-api-key: " + apiKey_;
    headers = curl_slist_append(headers, apiKeyHeader.c_str());

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, requestBody.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(requestBody.size()));
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseBody);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 20L);

    const CURLcode res = curl_easy_perform(curl);
    long httpStatus = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpStatus);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        throw std::runtime_error(
            std::string("HTTP request failed: ") + curl_easy_strerror(res));
    }

    if (httpStatus < 200 || httpStatus >= 300) {
        throw std::runtime_error(
            "Gemini API returned HTTP status " + std::to_string(httpStatus) +
            ": " + responseBody);
    }

    return responseBody;
}

std::string GeminiClient::getHint(const std::array<std::array<int, 9>, 9>& board,const std::array<std::array<bool, 9>, 9>& fixedCells) {
    if (board.size() != 9) {
        throw std::invalid_argument("Expected a 9x9 Sudoku board.");
    }
    for (const auto& row : board) {
        if (row.size() != 9) {
            throw std::invalid_argument("Expected each Sudoku row to have 9 columns.");
        }
    }

    const std::string prompt = buildPrompt(board,fixedCells);
    const std::string rawResponse = sendGenerateContentRequest(prompt);

    const auto parsed = nlohmann::json::parse(rawResponse);
    if (!parsed.contains("candidates") || !parsed["candidates"].is_array() || parsed["candidates"].empty()) {
        throw std::runtime_error("Unexpected Gemini response format: missing candidates.");
    }

    const auto& firstCandidate = parsed["candidates"][0];
    if (!firstCandidate.contains("content") ||
        !firstCandidate["content"].contains("parts") ||
        !firstCandidate["content"]["parts"].is_array() ||
        firstCandidate["content"]["parts"].empty() ||
        !firstCandidate["content"]["parts"][0].contains("text")) {
        throw std::runtime_error("Unexpected Gemini response format: missing text part.");
    }

    return firstCandidate["content"]["parts"][0]["text"].get<std::string>();
}