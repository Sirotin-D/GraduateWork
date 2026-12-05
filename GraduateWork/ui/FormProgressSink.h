#pragma once
#include "Solver.h"
#include "ProgressForm.h"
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
