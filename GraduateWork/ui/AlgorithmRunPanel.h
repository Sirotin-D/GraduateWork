#pragma once

namespace GraduateWork {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

	public ref class AlgorithmRunPanel : public System::Windows::Forms::GroupBox
	{
	public:
		AlgorithmRunPanel()
		{
			runButton = CreateButton(L"Запустить", RunTop, 0);
			summaryButton = CreateButton(L"Показать итоги", SummaryTop, 1);
			plotButton = CreateButton(L"Показать график", PlotTop, 2);

			summaryButton->BackColor = System::Drawing::SystemColors::Menu;
			summaryButton->Enabled = false;
			plotButton->BackColor = System::Drawing::SystemColors::Menu;
			plotButton->Enabled = false;

			runButton->Click += gcnew EventHandler(this, &AlgorithmRunPanel::OnRunClicked);
			summaryButton->Click += gcnew EventHandler(this, &AlgorithmRunPanel::OnSummaryClicked);
			plotButton->Click += gcnew EventHandler(this, &AlgorithmRunPanel::OnPlotClicked);

			this->SuspendLayout();
			this->Controls->Add(plotButton);
			this->Controls->Add(summaryButton);
			this->Controls->Add(runButton);
			this->Font = gcnew System::Drawing::Font(L"Georgia", 8.5F, FontStyle::Bold);
			this->Size = System::Drawing::Size(210, 190);
			this->TabStop = false;
			this->ResumeLayout(false);

			AccentColor = System::Drawing::SystemColors::Control;
		}

		event EventHandler^ RunClicked;
		event EventHandler^ SummaryClicked;
		event EventHandler^ PlotClicked;

		property Color AccentColor
		{
			Color get() { return accent; }
			void set(Color value)
			{
				accent = value;
				this->BackColor = value;
				runButton->BackColor = value;
			}
		}

		void EnableResultButtons()
		{
			summaryButton->Enabled = true;
			plotButton->Enabled = true;
		}

	private:
		literal int ButtonLeft = 15;
		literal int RunTop = 40;
		literal int SummaryTop = 90;
		literal int PlotTop = 140;

		Button^ CreateButton(String^ text, int top, int tabIndex)
		{
			Button^ button = gcnew Button();
			button->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			button->Font = gcnew System::Drawing::Font(L"Georgia", 9, FontStyle::Bold);
			button->Location = System::Drawing::Point(ButtonLeft, top);
			button->Size = System::Drawing::Size(154, 27);
			button->TabIndex = tabIndex;
			button->Text = text;
			button->UseVisualStyleBackColor = false;
			return button;
		}

		void OnRunClicked(Object^ sender, EventArgs^ e) { RunClicked(this, e); }
		void OnSummaryClicked(Object^ sender, EventArgs^ e) { SummaryClicked(this, e); }
		void OnPlotClicked(Object^ sender, EventArgs^ e) { PlotClicked(this, e); }

		Button^ runButton;
		Button^ summaryButton;
		Button^ plotButton;
		Color accent;
	};
}
