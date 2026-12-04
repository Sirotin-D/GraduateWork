#pragma once
#include "SolutionGridView.h"

namespace GraduateWork {

	using namespace System;
	using namespace System::Windows::Forms;

	ref class AlgorithmView
	{
	public:
		AlgorithmView(String^ name, bool parallel, String^ fileName, String^ plotTitlePrefix,
			Label^ stepsLabel, Label^ accuracyLabel, Label^ errorLabel, Label^ discMaxLabel,
			Label^ runtimeLabel, Label^ slaeAccuracyLabel,
			DataGridView^ dataGridView, Button^ summaryButton, Button^ plotButton)
			: Name(name),
			IsParallel(parallel),
			FileName(fileName),
			PlotTitlePrefix(plotTitlePrefix),
			StepsLabel(stepsLabel),
			AccuracyLabel(accuracyLabel),
			ErrorLabel(errorLabel),
			DiscMaxLabel(discMaxLabel),
			RuntimeLabel(runtimeLabel),
			SlaeAccuracyLabel(slaeAccuracyLabel),
			Grid(gcnew SolutionGridView(dataGridView)),
			SummaryButton(summaryButton),
			PlotButton(plotButton),
			PlotTitle(String::Empty)
		{
		}

		String^ Name;
		bool IsParallel;
		String^ FileName;
		String^ PlotTitlePrefix;

		Label^ StepsLabel;
		Label^ AccuracyLabel;
		Label^ ErrorLabel;
		Label^ DiscMaxLabel;
		Label^ RuntimeLabel;
		Label^ SlaeAccuracyLabel;

		SolutionGridView^ Grid;
		Button^ SummaryButton;
		Button^ PlotButton;

		int StepCount;
		double Accuracy;
		double DiscMax;
		double Error;
		double Runtime;
		double SlaeAccuracy;
		String^ PlotTitle;
	};
}
