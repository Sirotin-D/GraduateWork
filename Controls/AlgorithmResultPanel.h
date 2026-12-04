#pragma once
#include "NumberFormat.h"

namespace GraduateWork {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

	public ref class AlgorithmResultPanel : public System::Windows::Forms::GroupBox
	{
	public:
		AlgorithmResultPanel()
		{
			stepsValue = CreateValue(27, 6);
			accuracyValue = CreateValue(62, 7);
			errorValue = CreateValue(93, 8);
			discMaxValue = CreateValue(125, 9);
			slaeAccuracyValue = CreateValue(159, 10);
			runtimeValue = CreateValue(204, 11);

			this->SuspendLayout();
			AddCaption(L"Число итераций", 35, 0);
			AddCaption(L"Достигнутая точность", 63, 1);
			AddCaption(L"Общая погрешность", 94, 2);
			AddCaption(L"Невязка СЛАУ\r\n(норма Чебышева)", 119, 3);
			AddCaption(L"Погрешность решения\r\nСЛАУ", 159, 4);
			AddCaption(L"Время выполнения\r\nитерационного процесса, с", 200, 5);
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

		property Color AccentColor
		{
			Color get() { return accent; }
			void set(Color value)
			{
				accent = value;
				this->BackColor = value;
			}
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

		void AddCaption(String^ text, int top, int tabIndex)
		{
			Label^ caption = gcnew Label();
			caption->AutoSize = true;
			caption->Font = gcnew System::Drawing::Font(L"Georgia", 9, FontStyle::Bold);
			caption->Location = System::Drawing::Point(CaptionLeft, top);
			caption->TabIndex = tabIndex;
			caption->Text = text;
			this->Controls->Add(caption);
		}

		Label^ CreateValue(int top, int tabIndex)
		{
			Label^ value = gcnew Label();
			value->BackColor = Color::Gainsboro;
			value->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9);
			value->Location = System::Drawing::Point(ValueLeft, top);
			value->Margin = System::Windows::Forms::Padding(5, 0, 5, 0);
			value->Size = System::Drawing::Size(193, 24);
			value->TabIndex = tabIndex;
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
		Color accent;
	};
}
