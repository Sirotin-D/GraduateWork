#pragma once

namespace GraduateWork {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Diagnostics;
	using namespace System::IO;
	using namespace System::Windows::Forms;

	public ref class PlotLauncher abstract sealed
	{
	public:
		static String^ GeneratedDirectory()
		{
			String^ folder = Path::Combine(Application::StartupPath, GeneratedFolder);
			Directory::CreateDirectory(folder);
			return folder;
		}

		static void Run(String^ dataFileName, String^ title)
		{
			String^ scriptPath = Path::Combine(Application::StartupPath, ScriptsFolder, ScriptName);
			if (!File::Exists(scriptPath))
			{
				ShowError(String::Format(
					"The plotting script was not found:\n\n{0}\n\n"
					"The build copies it next to the executable, so check that the build succeeded.",
					scriptPath));
				return;
			}

			String^ dataPath = Path::Combine(GeneratedDirectory(), dataFileName);
			if (!File::Exists(dataPath))
			{
				ShowError(String::Format(
					"The data file was not found:\n\n{0}\n\n"
					"Run the algorithm first so that it writes the file.",
					dataPath));
				return;
			}

			String^ arguments = String::Format(
				"\"{0}\" \"{1}\" --title \"{2}\"", scriptPath, dataPath, title);

			if (TryRun(PythonLauncher, "-3 " + arguments))
			{
				return;
			}

			if (TryRun(PythonExecutable, arguments))
			{
				return;
			}

			ShowError(
				"Python could not be started: neither \"py\" nor \"python\" was found.\n\n"
				"Install Python, make sure it is on PATH, and that numpy and matplotlib "
				"are available to it.");
		}

	private:
		literal String^ ScriptsFolder = "scripts";
		literal String^ GeneratedFolder = "generated";
		literal String^ ScriptName = "show_plot.py";
		literal String^ PythonLauncher = "py";
		literal String^ PythonExecutable = "python";
		literal String^ Caption = "Plotting failed";

		literal int CommandNotFound = 9009;

		literal int MaxDetailLength = 1500;

		static bool TryRun(String^ fileName, String^ arguments)
		{
			ProcessStartInfo^ startInfo = gcnew ProcessStartInfo(fileName, arguments);
			startInfo->UseShellExecute = false;
			startInfo->CreateNoWindow = true;
			startInfo->RedirectStandardError = true;
			startInfo->RedirectStandardOutput = true;
			startInfo->WorkingDirectory = Application::StartupPath;

			Process^ process;
			try
			{
				process = Process::Start(startInfo);
			}
			catch (Win32Exception^)
			{
				return false;
			}

			process->BeginOutputReadLine();
			String^ errors = process->StandardError->ReadToEnd();
			process->WaitForExit();

			int exitCode = process->ExitCode;
			if (exitCode != 0)
			{
				ShowError(Describe(fileName, exitCode, errors));
			}

			return true;
		}

		static String^ Describe(String^ fileName, int exitCode, String^ errors)
		{
			if (exitCode == CommandNotFound)
			{
				return String::Format(
					"\"{0}\" exited without running the script.\n\n"
					"On Windows this usually means the Microsoft Store placeholder answered "
					"instead of a real interpreter. Install Python from python.org, or turn "
					"off the app execution alias for python.exe.",
					fileName);
			}

			String^ details = errors == nullptr ? String::Empty : errors->Trim();
			if (String::IsNullOrEmpty(details))
			{
				return String::Format(
					"\"{0}\" exited with code {1} and reported nothing.", fileName, exitCode);
			}

			if (details->Length > MaxDetailLength)
			{
				details = "..." + details->Substring(details->Length - MaxDetailLength);
			}

			return String::Format(
				"The plotting script failed (exit code {0}):\n\n{1}", exitCode, details);
		}

		static void ShowError(String^ message)
		{
			MessageBox::Show(message, Caption, MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	};
}
