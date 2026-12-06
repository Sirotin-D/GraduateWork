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

	void MainForm::ShowExactSolutionMessage() {
		String^ mess = L"Норма невязки меньше параметра " + BETHA
			+ L"\n Считается, что найдено точное решение разностной схемы";
		MessageBox::Show(mess, L"Найдено точное решение разностной схемы", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}

	void MainForm::RunAlgorithm(AlgorithmView^ view) {
		view->RunPanel->EnableResultButtons();
		resultMessage->Hide();

		SolverParameters parameters = ReadSolverParameters();

		progressForm->Show();
		progressForm->SetStatus(L"Вычисление");
		progressForm->Start(parameters.maxSteps);
		FormProgressSink progress(progressForm);

		SolverResult result;
		if (view->IsParallel) {
			ParallelAlgorithm algorithm(parameters);
			result = algorithm.Solve(progress);
		}
		else {
			SerialAlgorithm algorithm(parameters);
			result = algorithm.Solve(progress);
		}

		progressForm->Finish();

		if (result.exactSolution) {
			ShowExactSolutionMessage();
		}

		view->PlotTitle = view->PlotTitlePrefix + L"\nСетка (" + gridXInput->Text
			+ L", " + gridYInput->Text + L")";
		view->Summary = String::Format(SummaryTemplate,
			gcnew cli::array<Object^> {
				view->Name, gridXInput->Text, gridYInput->Text, epsInput->Text,
				result.stepCount, RoundResult(result.accuracy), RoundResult(result.discMax),
				RoundResult(result.error), result.runtime
			});

		view->ResultPanel->ShowResult(result.stepCount, result.accuracy, result.error,
			result.discMax, result.slaeAccuracy, result.runtime);

		progressForm->SetStatus(L"Построение таблицы");
		ShowSolution(view->GridPanel, result.V, parameters);
		PlotDataFile::Write(result.V, view->FileName, parameters);

		progressForm->Hide();

		resultMessage->ShowMessage(view->Summary);
	}

	AlgorithmView^ MainForm::ViewOf(System::Object^ sender) {
		return Object::ReferenceEquals(sender, serialView->RunPanel) ? serialView : parallelView;
	}

	System::Void MainForm::runRequested(System::Object^ sender, System::EventArgs^ e) {
		RunAlgorithm(ViewOf(sender));
	}

	System::Void MainForm::summaryRequested(System::Object^ sender, System::EventArgs^ e) {
		resultMessage->ShowMessage(ViewOf(sender)->Summary);
	}

	System::Void MainForm::plotRequested(System::Object^ sender, System::EventArgs^ e) {
		AlgorithmView^ view = ViewOf(sender);
		PlotLauncher::Run(PlotDataFile::PathOf(view->FileName), view->PlotTitle);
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