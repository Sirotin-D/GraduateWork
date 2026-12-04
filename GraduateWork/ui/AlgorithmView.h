#pragma once
#include "AlgorithmRunPanel.h"
#include "AlgorithmResultPanel.h"
#include "SolutionGridPanel.h"

namespace GraduateWork {

	using namespace System;
	using namespace System::Windows::Forms;

	ref class AlgorithmView
	{
	public:
		AlgorithmView(String^ name, bool parallel, String^ fileName, String^ plotTitlePrefix,
			AlgorithmRunPanel^ runPanel, AlgorithmResultPanel^ resultPanel,
			SolutionGridPanel^ gridPanel)
			: Name(name),
			IsParallel(parallel),
			FileName(fileName),
			PlotTitlePrefix(plotTitlePrefix),
			RunPanel(runPanel),
			ResultPanel(resultPanel),
			GridPanel(gridPanel),
			PlotTitle(String::Empty)
		{
		}

		String^ Name;
		bool IsParallel;
		String^ FileName;
		String^ PlotTitlePrefix;

		AlgorithmRunPanel^ RunPanel;
		AlgorithmResultPanel^ ResultPanel;
		SolutionGridPanel^ GridPanel;

		int StepCount;
		double Accuracy;
		double DiscMax;
		double Error;
		double Runtime;
		double SlaeAccuracy;
		String^ PlotTitle;
	};
}
