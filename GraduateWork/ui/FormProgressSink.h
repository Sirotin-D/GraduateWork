#pragma once
#include "Solver.h"
#include "ProgressForm.h"
#include <vcclr.h>

namespace GraduateWork {

	class FormProgressSink : public ProgressSink {
	public:
		FormProgressSink(ProgressForm^ progressForm, int maxStep)
			: form(progressForm),
			stride(maxStep / progressForm->progressBar1->Width > 0
				? maxStep / progressForm->progressBar1->Width : 1) {
		}

		void Report(int step) override {
			if (step % stride == 0) {
				form->progressBar1->Value = step;
			}
		}

	private:
		gcroot<ProgressForm^> form;
		int stride;
	};
}
