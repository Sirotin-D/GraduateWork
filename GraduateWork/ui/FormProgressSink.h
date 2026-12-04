#pragma once
#include "Solver.h"
#include "ProgressForm.h"
#include <vcclr.h>

namespace GraduateWork {

	/// <summary>
	/// Drives the progress bar on behalf of a run that knows nothing about
	/// forms. The bar can show no more positions than it has pixels, so how
	/// often a step is worth drawing is decided here, where that width is
	/// known, rather than inside the loop the run reports as its time.
	/// </summary>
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
