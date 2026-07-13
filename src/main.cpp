#include <iostream>

#include "parser.hpp"
#include "translator.hpp"

int main(int argc, char* argv[])
{
	if (argc > 1)
	{
		Parser parser(argv[1]);
		Translator translator;

		InstructionType currentInstructionType = parser.GetInstructionType();
		std::string binaryResult = "";

		while (parser.HasMoreLines())
		{
			parser.Advance();
			currentInstructionType = parser.GetInstructionType();
			switch (currentInstructionType)
			{
			case InstructionType::A_INSTRUCTION:
				std::cout << "A Instruction: " << parser.ParseSymbol() << std::endl;
				break;
			case InstructionType::C_INSTRUCTION:
				std::cout << "C Instruction: Dest = " << translator.TranslateDest(parser.ParseDest()) << " Comp = " << translator.TranslateComp(parser.ParseComp()) << " Jump = " << translator.TranslateJump(parser.ParseJump()) << std::endl;
				binaryResult = "111";
				binaryResult.append(translator.TranslateComp(parser.ParseComp()));
				binaryResult.append(translator.TranslateDest(parser.ParseDest()));
				binaryResult.append(translator.TranslateJump(parser.ParseJump()));
				std::cout << "Binary: " << binaryResult << std::endl;
				break;
			case InstructionType::L_INSTRUCTION:
				std::cout << "L Instruction: " << parser.ParseSymbol() << std::endl;
				break;
			}
		}
	}
}
