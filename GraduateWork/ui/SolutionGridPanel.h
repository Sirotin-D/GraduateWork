#pragma once
#include "Solver.h"

namespace GraduateWork {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

	public ref class SolutionGridPanel : public System::Windows::Forms::GroupBox
	{
	public:
		SolutionGridPanel()
		{
			grid = gcnew DataGridView();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(grid))->BeginInit();
			grid->AllowUserToAddRows = false;
			grid->AllowUserToDeleteRows = false;
			grid->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::None;
			grid->AutoSizeRowsMode = System::Windows::Forms::DataGridViewAutoSizeRowsMode::None;
			grid->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			grid->ColumnHeadersVisible = false;
			grid->DefaultCellStyle->BackColor = Color::LightGreen;
			grid->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9);
			grid->Location = System::Drawing::Point(13, 21);
			grid->ReadOnly = true;
			grid->RowHeadersVisible = false;
			grid->Size = System::Drawing::Size(840, 270);
			grid->TabIndex = 0;
			grid->VirtualMode = true;
			grid->CellValueNeeded += gcnew DataGridViewCellValueEventHandler(
				this, &SolutionGridPanel::SupplyCellValue);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(grid))->EndInit();

			this->SuspendLayout();
			this->Controls->Add(grid);
			this->Font = gcnew System::Drawing::Font(L"Georgia", 10, FontStyle::Bold);
			this->Size = System::Drawing::Size(860, 300);
			this->TabStop = false;
			this->ResumeLayout(false);

			AccentColor = System::Drawing::SystemColors::Control;
		}

		property Color AccentColor
		{
			Color get() { return accent; }
			void set(Color value)
			{
				accent = value;
				this->BackColor = value;
				grid->BackgroundColor = value;
			}
		}

		void ShowSolution(const matrix& V, const SolverParameters& parameters)
		{
			int n = (int)parameters.n;
			double h = parameters.h();
			double k = parameters.k();
			m = (int)parameters.m;

			values = gcnew cli::array<double, 2>(m + 1, n + 1);
			for (int j = 0; j <= m; j++) {
				for (int i = 0; i <= n; i++) {
					values[m - j, i] = ceil(V[j][i] * 1000) / 1000;
				}
			}

			xValues = gcnew cli::array<double>(n + 1);
			for (int i = 0; i <= n; i++) {
				xValues[i] = floor((parameters.a + i * h) * 1000) / 1000;
			}

			yValues = gcnew cli::array<double>(m + 1);
			for (int j = 0; j <= m; j++) {
				yValues[j] = floor((parameters.c + (m - j) * k) * 1000) / 1000;
			}

			grid->SuspendLayout();
			grid->RowCount = 0;
			grid->ColumnCount = n + 3;
			grid->RowCount = m + 3;

			for (int column = 0; column < grid->ColumnCount; column++) {
				grid->Columns[column]->Width = ColumnWidth;
			}
			grid->Columns[0]->DefaultCellStyle->BackColor = SystemColors::GradientInactiveCaption;
			grid->Columns[1]->DefaultCellStyle->BackColor = SystemColors::GradientInactiveCaption;
			grid->Rows[0]->DefaultCellStyle->BackColor = Color::PaleVioletRed;
			grid->Rows[1]->DefaultCellStyle->BackColor = Color::PaleVioletRed;
			for (int row = 0; row < 2; row++) {
				for (int column = 0; column < 2; column++) {
					grid->Rows[row]->Cells[column]->Style->BackColor = SystemColors::Window;
				}
			}

			grid->ResumeLayout();
			grid->Invalidate();
		}

	private:
		literal int ColumnWidth = 62;

		void SupplyCellValue(Object^ sender, DataGridViewCellValueEventArgs^ e)
		{
			int row = e->RowIndex;
			int column = e->ColumnIndex;

			if (values == nullptr
				|| row >= values->GetLength(0) + 2
				|| column >= values->GetLength(1) + 2) {
				return;
			}

			if (row == 0 && column == 1) {
				e->Value = Convert::ToString("i");
			}
			else if (row == 1 && column == 0) {
				e->Value = Convert::ToString("j");
			}
			else if (row == 1 && column == 1) {
				e->Value = Convert::ToString("Y / X");
			}
			else if (row == 0 && column >= 2) {
				e->Value = Convert::ToString(column - 2);
			}
			else if (row == 1 && column >= 2) {
				e->Value = xValues[column - 2];
			}
			else if (row >= 2 && column == 0) {
				e->Value = m + 2 - row;
			}
			else if (row >= 2 && column == 1) {
				e->Value = yValues[row - 2];
			}
			else if (row >= 2 && column >= 2) {
				e->Value = values[row - 2, column - 2];
			}
		}

		DataGridView^ grid;
		cli::array<double, 2>^ values;
		cli::array<double>^ xValues;
		cli::array<double>^ yValues;
		int m;
		Color accent;
	};
}
