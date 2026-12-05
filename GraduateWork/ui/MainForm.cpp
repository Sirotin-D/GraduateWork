#include "MainForm.h"

using namespace System;
using namespace System::Windows::Forms;


namespace GraduateWork {

	SolverParameters MainForm::ReadSolverParameters() {
		SolverParameters parameters;
		parameters.n = Convert::ToInt32(gridXInput->Text);
		parameters.m = Convert::ToInt32(gridYInput->Text);
		parameters.maxSteps = Convert::ToInt32(maxStepsInput->Text);
		parameters.eps = Convert::ToDouble(epsInput->Text);
		parameters.threads = Convert::ToInt32(threadsInput->Text);
		return parameters;
	}

	void MainForm::ShowSolution(SolutionGridPanel^ panel, const matrix& V,
		const SolverParameters& parameters) {
		const int n = (int)parameters.n;
		const int m = (int)parameters.m;
		const double h = parameters.h();
		const double k = parameters.k();

		cli::array<double, 2>^ cells = gcnew cli::array<double, 2>(m + 1, n + 1);
		for (int j = 0; j <= m; j++) {
			for (int i = 0; i <= n; i++) {
				cells[m - j, i] = ceil(V[j][i] * 1000) / 1000;
			}
		}

		cli::array<double>^ columnValues = gcnew cli::array<double>(n + 1);
		for (int i = 0; i <= n; i++) {
			columnValues[i] = floor((parameters.a + i * h) * 1000) / 1000;
		}

		cli::array<double>^ rowValues = gcnew cli::array<double>(m + 1);
		for (int j = 0; j <= m; j++) {
			rowValues[j] = floor((parameters.c + (m - j) * k) * 1000) / 1000;
		}

		panel->ShowSolution(cells, columnValues, rowValues);
	}

	void MainForm::DisplayResultOnMessageBox(AlgorithmView^ view) {
		resultMessage->ShowMessage(String::Format(SummaryTemplate,
			gcnew cli::array<Object^> {
				view->Name, gridXInput->Text, gridYInput->Text, epsInput->Text,
				view->StepCount, RoundResult(view->Accuracy), RoundResult(view->DiscMax),
				RoundResult(view->Error), view->Runtime
			}));
	}

	void MainForm::ShowExactSolutionMessage() {
		String^ mess = L"Норма невязки меньше параметра " + BETHA
			+ L"\n Считается, что найдено точное решение разностной схемы";
		MessageBox::Show(mess, L"Найдено точное решение разностной схемы", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}

	SolverResult MainForm::Compute(AlgorithmView^ view, const SolverParameters& parameters) {
		progressForm->Show();
		progressForm->SetStatus(L"Вычисление");
		progressForm->Start(parameters.maxSteps);
		FormProgressSink progress(progressForm);

		SolverResult result = view->IsParallel ? SolveParallel(parameters, progress)
			: SolveSerial(parameters, progress);

		progressForm->Finish();
		return result;
	}

	void MainForm::Publish(AlgorithmView^ view, const SolverResult& result,
		const SolverParameters& parameters) {
		view->StepCount = result.stepCount;
		view->Accuracy = result.accuracy;
		view->DiscMax = result.discMax;
		view->Error = result.error;
		view->Runtime = result.runtime;
		view->SlaeAccuracy = result.slaeAccuracy;
		view->PlotTitle = view->PlotTitlePrefix + L"\nСетка (" + gridXInput->Text
			+ L", " + gridYInput->Text + L")";

		view->ResultPanel->ShowResult(view->StepCount, view->Accuracy, view->Error,
			view->DiscMax, view->SlaeAccuracy, view->Runtime);

		progressForm->SetStatus(L"Построение таблицы");
		ShowSolution(view->GridPanel, result.V, parameters);

		SolutionFile::Write(result.V, view->FileName, parameters);

		progressForm->Hide();
	}

	void MainForm::RunAlgorithm(AlgorithmView^ view) {
		view->RunPanel->EnableResultButtons();
		resultMessage->Hide();

		SolverParameters parameters = ReadSolverParameters();
		SolverResult result = Compute(view, parameters);

		if (result.exactSolution) {
			ShowExactSolutionMessage();
		}

		Publish(view, result, parameters);
		DisplayResultOnMessageBox(view);
	}

	System::Void MainForm::serialRunRequested(System::Object^ sender, System::EventArgs^ e) {
		RunAlgorithm(serialView);
	}

	System::Void MainForm::serialSummaryRequested(System::Object^ sender, System::EventArgs^ e) {
		DisplayResultOnMessageBox(serialView);
	}

	System::Void MainForm::serialPlotRequested(System::Object^ sender, System::EventArgs^ e) {
		PlotLauncher::Run(SolutionFile::PathOf(serialView->FileName), serialView->PlotTitle);
	}

	System::Void MainForm::parallelRunRequested(System::Object^ sender, System::EventArgs^ e) {
		RunAlgorithm(parallelView);
	}

	System::Void MainForm::parallelSummaryRequested(System::Object^ sender, System::EventArgs^ e) {
		DisplayResultOnMessageBox(parallelView);
	}

	System::Void MainForm::parallelPlotRequested(System::Object^ sender, System::EventArgs^ e) {
		PlotLauncher::Run(SolutionFile::PathOf(parallelView->FileName), parallelView->PlotTitle);
	}
}

[STAThread]
void main()
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);

	GraduateWork::MainForm form;
	Application::Run(% form);
}