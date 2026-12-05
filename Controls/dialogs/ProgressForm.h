#pragma once

namespace GraduateWork {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Сводка для ProgressForm
	/// </summary>
	public ref class ProgressForm : public System::Windows::Forms::Form
	{
	public:
		ProgressForm(void)
		{
			InitializeComponent();
			//
			//TODO: добавьте код конструктора
			//
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~ProgressForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::ProgressBar^ progressBar1;
	private: int reportingStride;
	private: System::Windows::Forms::Label^ statusLabel;
	protected:

	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(ProgressForm::typeid));
			this->progressBar1 = (gcnew System::Windows::Forms::ProgressBar());
			this->statusLabel = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// progressBar1
			// 
			this->progressBar1->Location = System::Drawing::Point(60, 30);
			this->progressBar1->Maximum = 20000;
			this->progressBar1->Name = L"progressBar1";
			this->progressBar1->Size = System::Drawing::Size(450, 25);
			this->progressBar1->TabIndex = 0;
			// 
			// statusLabel
			// 
			this->statusLabel->Location = System::Drawing::Point(60, 62);
			this->statusLabel->Name = L"statusLabel";
			this->statusLabel->Size = System::Drawing::Size(450, 18);
			this->statusLabel->TabIndex = 1;
			this->statusLabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// ProgressForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(584, 95);
			this->ControlBox = false;
			this->Controls->Add(this->statusLabel);
			this->Controls->Add(this->progressBar1);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"ProgressForm";
			this->ShowIcon = true;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Прогресс алгоритма";
			this->ResumeLayout(false);

		}
#pragma endregion
	public: void SetStatus(System::String^ text) {
		statusLabel->Text = text;
		statusLabel->Update();
	}

	public: void Start(int maxStep) {
		progressBar1->Value = 0;
		progressBar1->Maximum = maxStep;
		reportingStride = maxStep / progressBar1->Width > 0
			? maxStep / progressBar1->Width : 1;
	}

	public: void ReportStep(int step) {
		if (step % reportingStride == 0) {
			progressBar1->Value = step;
		}
	}

	public: void Finish() {
		progressBar1->Value = progressBar1->Maximum;
	}
	};
}
