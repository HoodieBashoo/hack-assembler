#pragma once

#include <string>
#include <fstream>

enum class InstructionType 
{
	A_INSTRUCTION,
	C_INSTRUCTION,
	L_INSTRUCTION,
	INVALID_INSTRUCTION
};

class Parser final
{
private:
	std::ifstream m_file;
	std::string m_currentInstruction;
	InstructionType m_currentInstructionType;
public:
	explicit Parser(std::string fileName);
	~Parser() = default;

	Parser(const Parser& other) = delete;
	Parser& operator=(const Parser& other) = delete;
	Parser(Parser&& other) = delete;
	Parser& operator=(Parser&& other) = delete;

	bool HasMoreLines();
	void Advance();
	void Reset();
	InstructionType GetInstructionType() const;
	std::string ParseSymbol() const;
	std::string ParseDest() const;
	std::string ParseComp() const;
	std::string ParseJump() const;
private:
	void CalcInstructionType();
	bool IsValidInstruction() const;
	bool IsEmptyLine(const char* s) const;
};
