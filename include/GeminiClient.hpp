#pragma once

#include <string>
#include <array>

class GeminiClient {
public:
    GeminiClient(std::string model = "gemini-3.5-flash-lite");

    std::string getHint(const std::array<std::array<int, 9>, 9>& board,const std::array<std::array<bool, 9>, 9>& fixedCells);

private:
    std::string apiKey_;
    std::string my_model;

    static std::string buildPrompt(const std::array<std::array<int, 9>, 9>& board,const std::array<std::array<bool, 9>, 9>& fixedCells);
    std::string sendGenerateContentRequest(const std::string& prompt) const;
};