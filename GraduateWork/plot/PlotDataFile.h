#pragma once
#include "Algorithm.h"
#include <fstream>
#include <string>
#include <msclr/marshal_cppstd.h>

namespace GraduateWork {

	using namespace System;
	using namespace System::IO;
	using namespace System::Windows::Forms;

	ref class PlotDataFile abstract sealed
	{
	public:
		static String^ PathOf(String^ fileName)
		{
			return Path::Combine(Folder(), fileName);
		}

		static void Write(const matrix& V, String^ fileName, const SolverParameters& parameters)
		{
			String^ path = PathOf(fileName);
			const double h = parameters.h();
			const double k = parameters.k();
			std::ofstream file(msclr::interop::marshal_as<std::string>(path));
			for (int j = 0; j < parameters.m + 1; j++) {
				for (int i = 0; i < parameters.n + 1; i++) {
					file << parameters.a + i * h << "\t" << parameters.c + j * k
						<< "\t" << V[j][i] << "\n";
				}
			}
		}

	private:
		literal String^ GeneratedFolder = "generated";

		static String^ Folder()
		{
			String^ folder = Path::Combine(Application::StartupPath, GeneratedFolder);
			Directory::CreateDirectory(folder);
			return folder;
		}
	};
}
