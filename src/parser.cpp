#include "parser.hpp"

Parser::Parser(std::string fileName) :
	m_file(fileName),
	m_currentInstruction(""),
	m_currentInstructionType(InstructionType::INVALID_INSTRUCTION)
{}

bool Parser::HasMoreLines()
{
	char nextCharacter = m_file.peek();
	return nextCharacter != std::char_traits<char>::eof();
}

void Parser::Advance()
{
	do
	{
		std::getline(m_file, m_currentInstruction);
	} 
	while (!IsValidInstruction());

	CalcInstructionType();
}

void Parser::Reset()
{
	m_file.clear();
	m_file.seekg(0);
}

InstructionType Parser::GetInstructionType() const
{
	return m_currentInstructionType;
}

std::string Parser::ParseSymbol() const
{
	switch (m_currentInstructionType)
	{
	case InstructionType::A_INSTRUCTION:
		return m_currentInstruction.substr(1);
	case InstructionType::L_INSTRUCTION:
		return m_currentInstruction.substr(1, m_currentInstruction.length() - 2);
	default:
		return "";
	}
}

std::string Parser::ParseDest() const
{
	short endIndex = m_currentInstruction.find('=');
	if (endIndex == std::string::npos) { return "null"; }

	return m_currentInstruction.substr(0, endIndex);
}

std::string Parser::ParseComp() const
{
	short startIndex = m_currentInstruction.find('=');
	startIndex++;

	short endIndex = m_currentInstruction.find(';');
	if (endIndex == std::string::npos) { endIndex = m_currentInstruction.length(); }
	endIndex--;

	short substringLength = (endIndex - startIndex) + 1;

	return m_currentInstruction.substr(startIndex, substringLength);
}

std::string Parser::ParseJump() const
{
	short startIndex = m_currentInstruction.find(';');
	if (startIndex == std::string::npos) { return "null"; }
	startIndex++;

	return m_currentInstruction.substr(startIndex);
}

void Parser::CalcInstructionType()
{
	if (m_currentInstruction == "")
	{ 
		m_currentInstructionType = InstructionType::INVALID_INSTRUCTION; 
		return;
	}

	// Remove whitespace characters
	m_currentInstruction.erase(
		std::remove_if(m_currentInstruction.begin(), 
			m_currentInstruction.end(), std::isspace), 
		m_currentInstruction.end()
	);

	char firstCharacter = m_currentInstruction[0];
	switch (firstCharacter)
	{
	case '@':
		m_currentInstructionType = InstructionType::A_INSTRUCTION;
		break;
	case '(':
		m_currentInstructionType = InstructionType::L_INSTRUCTION;
		break;
	default:
		m_currentInstructionType = InstructionType::C_INSTRUCTION;
		break;
	}
}

bool Parser::IsValidInstruction() const
{
	if (IsEmptyLine(&m_currentInstruction[0])) { return false; }
	if (m_currentInstruction.find("//") != std::string::npos) { return false; }

	return true;
}

bool Parser::IsEmptyLine(const char* s) const
{
	while (*s) {
		if (!isspace(*s))
			return false;
		s++;
	}
	return true;
}
