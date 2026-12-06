#pragma once
#include "Algorithm.h"
#using <Controls.dll>
#include <vcclr.h>

namespace GraduateWork {

	class FormProgressSink : public ProgressSink {
	public:
		FormProgressSink(ProgressForm^ progressForm) : form(progressForm) {
		}

		void Report(int step) override {
			form->ReportStep(step);
		}

	private:
		gcroot<ProgressForm^> form;
	};
}
