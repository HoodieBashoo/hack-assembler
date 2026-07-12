#pragma once

#include <string>
#include <fstream>

enum class InstructionType 
{
	A_INSTRUCTION,
	C_INSTRUCTION,
	L_INSTRUCTION
};

class Parser final
{
private:
	std::ofstream& m_file;
public:
	explicit Parser(std::ofstream& file);
	~Parser() = default;

	Parser(const Parser& other) = delete;
	Parser& operator=(const Parser& other) = delete;
	Parser(Parser&& other) = delete;
	Parser& operator=(Parser&& other) = delete;

	bool HasMoreLines();
	void Advance();
	InstructionType GetInstructionType();
	std::string GetSymbol();
	std::string GetDest();
	std::string GetComp();
	std::string GetJump();
};
