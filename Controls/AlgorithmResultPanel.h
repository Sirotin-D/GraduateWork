#pragma once
#include "AlgorithmPanel.h"
#include "NumberFormat.h"

namespace GraduateWork {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

	public ref class AlgorithmResultPanel : public AlgorithmPanel
	{
	public:
		AlgorithmResultPanel()
		{
			stepsValue = CreateValue(0);
			accuracyValue = CreateValue(1);
			errorValue = CreateValue(2);
			discMaxValue = CreateValue(3);
			slaeAccuracyValue = CreateValue(4);
			runtimeValue = CreateValue(5);

			this->SuspendLayout();
			AddCaption(L"Число итераций", 0);
			AddCaption(L"Достигнутая точность", 1);
			AddCaption(L"Общая погрешность", 2);
			AddCaption(L"Невязка СЛАУ\r\n(норма Чебышева)", 3);
			AddCaption(L"Погрешность решения\r\nСЛАУ", 4);
			AddCaption(L"Время выполнения\r\nитерационного процесса, с", 5);
			this->Controls->Add(stepsValue);
			this->Controls->Add(accuracyValue);
			this->Controls->Add(errorValue);
			this->Controls->Add(discMaxValue);
			this->Controls->Add(slaeAccuracyValue);
			this->Controls->Add(runtimeValue);
			this->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->Font = gcnew System::Drawing::Font(L"Georgia", 9, FontStyle::Bold);
			this->Size = System::Drawing::Size(410, 245);
			this->TabStop = false;
			this->ResumeLayout(false);
			this->PerformLayout();

			AccentColor = System::Drawing::SystemColors::Control;
		}

		void ShowResult(int stepCount, double accuracy, double error, double discMax,
			double slaeAccuracy, double runtime)
		{
			Display(stepsValue, Convert::ToString(stepCount));
			Display(accuracyValue, Convert::ToString(RoundResult(accuracy)));
			Display(errorValue, Convert::ToString(RoundResult(error)));
			Display(discMaxValue, Convert::ToString(RoundResult(discMax)));
			Display(slaeAccuracyValue, Convert::ToString(RoundResult(slaeAccuracy)));
			Display(runtimeValue, Convert::ToString(runtime));
		}

	private:
		literal int CaptionLeft = 6;
		literal int ValueLeft = 198;
		literal int ValueWidth = 193;
		literal int ValueHeight = 24;
		literal int FirstRowTop = 30;
		literal int RowHeight = 35;
		literal int RowCount = 6;

		static int CenteredTop(int row, int height)
		{
			return FirstRowTop + row * RowHeight + (RowHeight - height) / 2;
		}

		void AddCaption(String^ text, int row)
		{
			Label^ caption = gcnew Label();
			caption->AutoSize = true;
			caption->Font = gcnew System::Drawing::Font(L"Georgia", 9, FontStyle::Bold);
			caption->TabIndex = row;
			caption->Text = text;
			caption->Location = System::Drawing::Point(CaptionLeft,
				CenteredTop(row, caption->GetPreferredSize(System::Drawing::Size::Empty).Height));
			this->Controls->Add(caption);
		}

		Label^ CreateValue(int row)
		{
			Label^ value = gcnew Label();
			value->BackColor = Color::Gainsboro;
			value->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9);
			value->Location = System::Drawing::Point(ValueLeft, CenteredTop(row, ValueHeight));
			value->Margin = System::Windows::Forms::Padding(5, 0, 5, 0);
			value->Size = System::Drawing::Size(ValueWidth, ValueHeight);
			value->TabIndex = RowCount + row;
			value->Visible = false;
			return value;
		}

		static void Display(Label^ label, String^ text)
		{
			label->Text = text;
			label->Visible = true;
		}

		Label^ stepsValue;
		Label^ accuracyValue;
		Label^ errorValue;
		Label^ discMaxValue;
		Label^ slaeAccuracyValue;
		Label^ runtimeValue;
	};
}
