#include <iostream>

#include "parser.hpp"

int main(int argc, char* argv[])
{
	if (argc > 1)
	{
		Parser parser(argv[1]);
		while (parser.HasMoreLines())
		{
			parser.Advance();
			InstructionType currentInstructionType = parser.GetInstructionType();
			switch (currentInstructionType)
			{
			case InstructionType::A_INSTRUCTION:
				std::cout << "A Instruction: " << parser.GetSymbol() << std::endl;
				break;
			case InstructionType::C_INSTRUCTION:
				std::cout << "C Instruction: Dest = " << parser.GetDest() << " Comp = " << parser.GetComp() << " Jump = " << parser.GetDest() << std::endl;
				break;
			case InstructionType::L_INSTRUCTION:
				std::cout << "L Instruction: " << parser.GetSymbol() << std::endl;
				break;
			}
		}
	}
}
