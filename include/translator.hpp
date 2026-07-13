#pragma once

#include <string>
#include <unordered_map>

extern std::unordered_map<std::string, std::string> destCodes;
extern std::unordered_map<std::string, std::string> compCodes0;
extern std::unordered_map<std::string, std::string> compCodes1;
extern std::unordered_map<std::string, std::string> jumpCodes;

// TODO: Since this has no variables, it would be better as a namespace than a class
class Translator final
{
public:
	Translator() = default;
	~Translator() = default;

	Translator(const Translator& other) = delete;
	Translator& operator=(const Translator& other) = delete;
	Translator(Translator&& other) = delete;
	Translator& operator=(Translator&& other) = delete;

	std::string TranslateDest(std::string input) const;
	std::string TranslateComp(std::string input) const;
	std::string TranslateJump(std::string input) const;
};
