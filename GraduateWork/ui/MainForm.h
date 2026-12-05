#pragma once
#include "Solver.h"
#include "ResultMessageBox.h"
#include "ProgressForm.h"
#include "PlotLauncher.h"
#include "FormProgressSink.h"
#include "NumberFormat.h"
#include "AlgorithmView.h"
#include <string>
#include <msclr/marshal_cppstd.h>
namespace GraduateWork {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Сводка для MainForm
	/// </summary>
	public ref class MainForm : public System::Windows::Forms::Form
	{
		ResultMessageBox^ resultMessage = gcnew ResultMessageBox;
		ProgressForm^ progressForm = gcnew ProgressForm;
		AlgorithmView^ serialView;
		AlgorithmView^ parallelView;
		literal String^ SerialAlgorithmName = L"Последовательный";
		literal String^ SerialFileName = L"out.txt";
		literal String^ SerialPlotTitlePrefix = L"График численного решения для последовательного алгоритма";
		literal String^ ParallelAlgorithmName = L"Параллельный";
		literal String^ ParallelFileName = L"out_parallel.txt";
		literal String^ ParallelPlotTitlePrefix = L"График численного решения для параллельного алгоритма";
	public:
		MainForm(void)
		{
			InitializeComponent();
			serialView = gcnew AlgorithmView(SerialAlgorithmName, false,
				SerialFileName, SerialPlotTitlePrefix,
				serialRunPanel, serialResultPanel, serialGridPanel);
			parallelView = gcnew AlgorithmView(ParallelAlgorithmName, true,
				ParallelFileName, ParallelPlotTitlePrefix,
				parallelRunPanel, parallelResultPanel, parallelGridPanel);
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~MainForm()
		{
			if (components)
			{
				delete components;
			}
		}
	protected:
	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::NumericUpDown^ numericUpDown5;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::NumericUpDown^ numericUpDown4;
	private: System::Windows::Forms::NumericUpDown^ numericUpDown3;
	private: System::Windows::Forms::NumericUpDown^ numericUpDown2;
	private: System::Windows::Forms::NumericUpDown^ numericUpDown1;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label2;
	private: GraduateWork::AlgorithmRunPanel^ serialRunPanel;
	private: GraduateWork::AlgorithmRunPanel^ parallelRunPanel;
	private: GraduateWork::AlgorithmResultPanel^ serialResultPanel;
	private: GraduateWork::AlgorithmResultPanel^ parallelResultPanel;
	private: GraduateWork::SolutionGridPanel^ serialGridPanel;
	private: GraduateWork::SolutionGridPanel^ parallelGridPanel;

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MainForm::typeid));
			this->parallelGridPanel = (gcnew GraduateWork::SolutionGridPanel());
			this->serialGridPanel = (gcnew GraduateWork::SolutionGridPanel());
			this->panel2 = (gcnew System::Windows::Forms::Panel());
			this->parallelResultPanel = (gcnew GraduateWork::AlgorithmResultPanel());
			this->serialResultPanel = (gcnew GraduateWork::AlgorithmResultPanel());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->parallelRunPanel = (gcnew GraduateWork::AlgorithmRunPanel());
			this->serialRunPanel = (gcnew GraduateWork::AlgorithmRunPanel());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->numericUpDown5 = (gcnew System::Windows::Forms::NumericUpDown());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->numericUpDown4 = (gcnew System::Windows::Forms::NumericUpDown());
			this->numericUpDown3 = (gcnew System::Windows::Forms::NumericUpDown());
			this->numericUpDown2 = (gcnew System::Windows::Forms::NumericUpDown());
			this->numericUpDown1 = (gcnew System::Windows::Forms::NumericUpDown());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->panel2->SuspendLayout();
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown5))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown4))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown3))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown2))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown1))->BeginInit();
			this->SuspendLayout();
			// 
			// parallelGridPanel
			// 
			this->parallelGridPanel->AccentColor = System::Drawing::SystemColors::ActiveCaption;
			this->parallelGridPanel->Location = System::Drawing::Point(460, 590);
			this->parallelGridPanel->Name = L"parallelGridPanel";
			this->parallelGridPanel->TabIndex = 6;
			this->parallelGridPanel->Text = L"Численное решение параллельного алгоритма";
			// 
			// serialGridPanel
			// 
			this->serialGridPanel->AccentColor = System::Drawing::Color::RosyBrown;
			this->serialGridPanel->Location = System::Drawing::Point(460, 280);
			this->serialGridPanel->Name = L"serialGridPanel";
			this->serialGridPanel->TabIndex = 5;
			this->serialGridPanel->Text = L"Численное решение последовательного алгоритма";
			// 
			// panel2
			// 
			this->panel2->BackColor = System::Drawing::Color::DarkGray;
			this->panel2->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->panel2->Controls->Add(this->parallelResultPanel);
			this->panel2->Controls->Add(this->serialResultPanel);
			this->panel2->Location = System::Drawing::Point(460, 0);
			this->panel2->Name = L"panel2";
			this->panel2->Size = System::Drawing::Size(860, 270);
			this->panel2->TabIndex = 2;
			// 
			// parallelResultPanel
			// 
			this->parallelResultPanel->AccentColor = System::Drawing::SystemColors::ActiveCaption;
			this->parallelResultPanel->Location = System::Drawing::Point(440, 10);
			this->parallelResultPanel->Name = L"parallelResultPanel";
			this->parallelResultPanel->TabIndex = 4;
			this->parallelResultPanel->Text = L"Результаты работы параллельного алгоритма";
			// 
			// serialResultPanel
			// 
			this->serialResultPanel->AccentColor = System::Drawing::Color::RosyBrown;
			this->serialResultPanel->Location = System::Drawing::Point(10, 10);
			this->serialResultPanel->Name = L"serialResultPanel";
			this->serialResultPanel->TabIndex = 3;
			this->serialResultPanel->Text = L"Результаты работы последовательного алгоритма";
			// 
			// panel1
			// 
			this->panel1->BackColor = System::Drawing::Color::LightGray;
			this->panel1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->panel1->Controls->Add(this->parallelRunPanel);
			this->panel1->Controls->Add(this->serialRunPanel);
			this->panel1->Controls->Add(this->pictureBox1);
			this->panel1->Controls->Add(this->numericUpDown5);
			this->panel1->Controls->Add(this->label5);
			this->panel1->Controls->Add(this->numericUpDown4);
			this->panel1->Controls->Add(this->numericUpDown3);
			this->panel1->Controls->Add(this->numericUpDown2);
			this->panel1->Controls->Add(this->numericUpDown1);
			this->panel1->Controls->Add(this->label4);
			this->panel1->Controls->Add(this->label3);
			this->panel1->Controls->Add(this->label2);
			this->panel1->Controls->Add(this->label1);
			this->panel1->Location = System::Drawing::Point(0, 0);
			this->panel1->Name = L"panel1";
			this->panel1->RightToLeft = System::Windows::Forms::RightToLeft::No;
			this->panel1->Size = System::Drawing::Size(448, 890);
			this->panel1->TabIndex = 1;
			// 
			// parallelRunPanel
			// 
			this->parallelRunPanel->AccentColor = System::Drawing::SystemColors::ActiveCaption;
			this->parallelRunPanel->Location = System::Drawing::Point(224, 380);
			this->parallelRunPanel->Name = L"parallelRunPanel";
			this->parallelRunPanel->TabIndex = 13;
			this->parallelRunPanel->Text = L"Параллельный алгоритм";
			this->parallelRunPanel->RunClicked += gcnew System::EventHandler(this, &MainForm::parallelRunRequested);
			this->parallelRunPanel->SummaryClicked += gcnew System::EventHandler(this, &MainForm::parallelSummaryRequested);
			this->parallelRunPanel->PlotClicked += gcnew System::EventHandler(this, &MainForm::parallelPlotRequested);
			// 
			// serialRunPanel
			// 
			this->serialRunPanel->AccentColor = System::Drawing::Color::RosyBrown;
			this->serialRunPanel->Location = System::Drawing::Point(8, 380);
			this->serialRunPanel->Name = L"serialRunPanel";
			this->serialRunPanel->TabIndex = 12;
			this->serialRunPanel->Text = L"Последовательный алгоритм";
			this->serialRunPanel->RunClicked += gcnew System::EventHandler(this, &MainForm::serialRunRequested);
			this->serialRunPanel->SummaryClicked += gcnew System::EventHandler(this, &MainForm::serialSummaryRequested);
			this->serialRunPanel->PlotClicked += gcnew System::EventHandler(this, &MainForm::serialPlotRequested);
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(8, 8);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(405, 160);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			// 
			// numericUpDown5
			// 
			this->numericUpDown5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->numericUpDown5->Location = System::Drawing::Point(296, 337);
			this->numericUpDown5->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 8, 0, 0, 0 });
			this->numericUpDown5->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->numericUpDown5->Name = L"numericUpDown5";
			this->numericUpDown5->Size = System::Drawing::Size(102, 22);
			this->numericUpDown5->TabIndex = 9;
			this->numericUpDown5->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->label5->Location = System::Drawing::Point(5, 324);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(247, 32);
			this->label5->TabIndex = 8;
			this->label5->Text = L"Число потоков \r\n(для параллельного алгоритма)\r\n";
			// 
			// numericUpDown4
			// 
			this->numericUpDown4->DecimalPlaces = 8;
			this->numericUpDown4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->numericUpDown4->Location = System::Drawing::Point(249, 293);
			this->numericUpDown4->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 327680 });
			this->numericUpDown4->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 983040 });
			this->numericUpDown4->Name = L"numericUpDown4";
			this->numericUpDown4->Size = System::Drawing::Size(149, 22);
			this->numericUpDown4->TabIndex = 7;
			this->numericUpDown4->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 524288 });
			// 
			// numericUpDown3
			// 
			this->numericUpDown3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->numericUpDown3->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100, 0, 0, 0 });
			this->numericUpDown3->Location = System::Drawing::Point(249, 251);
			this->numericUpDown3->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 50000, 0, 0, 0 });
			this->numericUpDown3->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->numericUpDown3->Name = L"numericUpDown3";
			this->numericUpDown3->Size = System::Drawing::Size(149, 22);
			this->numericUpDown3->TabIndex = 6;
			this->numericUpDown3->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1000, 0, 0, 0 });
			// 
			// numericUpDown2
			// 
			this->numericUpDown2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->numericUpDown2->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10, 0, 0, 0 });
			this->numericUpDown2->Location = System::Drawing::Point(249, 212);
			this->numericUpDown2->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5000, 0, 0, 0 });
			this->numericUpDown2->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
			this->numericUpDown2->Name = L"numericUpDown2";
			this->numericUpDown2->Size = System::Drawing::Size(149, 22);
			this->numericUpDown2->TabIndex = 5;
			this->numericUpDown2->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 200, 0, 0, 0 });
			// 
			// numericUpDown1
			// 
			this->numericUpDown1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->numericUpDown1->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10, 0, 0, 0 });
			this->numericUpDown1->Location = System::Drawing::Point(249, 181);
			this->numericUpDown1->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5000, 0, 0, 0 });
			this->numericUpDown1->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
			this->numericUpDown1->Name = L"numericUpDown1";
			this->numericUpDown1->Size = System::Drawing::Size(149, 22);
			this->numericUpDown1->TabIndex = 4;
			this->numericUpDown1->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 200, 0, 0, 0 });
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->label4->Location = System::Drawing::Point(5, 281);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(193, 32);
			this->label4->TabIndex = 3;
			this->label4->Text = L"Критерий выхода\r\nметода по точности, eps";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->label3->Location = System::Drawing::Point(5, 239);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(193, 32);
			this->label3->TabIndex = 2;
			this->label3->Text = L"Максимальное число \r\n итераций метода, Nmax";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->label2->Location = System::Drawing::Point(5, 212);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(190, 16);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Разбиение сетки по y, m";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->label1->Location = System::Drawing::Point(5, 181);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(185, 16);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Разбиение сетки по x, n";
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1320, 890);
			this->Controls->Add(this->parallelGridPanel);
			this->Controls->Add(this->serialGridPanel);
			this->Controls->Add(this->panel2);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MaximizeBox = false;
			this->Name = L"MainForm";
			this->Text = L"Задача Дирихле для уравнения Пуассона. Метод сопряжённых градиентов. Последовател"
				L"ьная и параллельная реализация";
			this->panel2->ResumeLayout(false);
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown5))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown4))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown3))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown2))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown1))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion

	private: static std::string GeneratedFilePath(const std::string& fileName)
	{
		return msclr::interop::marshal_as<std::string>(PlotLauncher::GeneratedDirectory())
			+ "\\" + fileName;
	}

	private: SolverParameters ReadSolverParameters() {
		SolverParameters parameters;
		parameters.n = Convert::ToInt32(numericUpDown1->Text);
		parameters.m = Convert::ToInt32(numericUpDown2->Text);
		parameters.maxSteps = Convert::ToInt32(numericUpDown3->Text);
		parameters.eps = Convert::ToDouble(numericUpDown4->Text);
		parameters.threads = Convert::ToInt32(numericUpDown5->Text);
		return parameters;
	}

	private: static void WriteSolutionFile(const matrix& V, const std::string& fileName,
		const SolverParameters& parameters) {
		const double h = parameters.h();
		const double k = parameters.k();
		ofstream file(GeneratedFilePath(fileName));
		for (int j = 0; j < parameters.m + 1; j++) {
			for (int i = 0; i < parameters.n + 1; i++) {
				file << parameters.a + i * h << "\t" << parameters.c + j * k
					<< "\t" << V[j][i] << "\n";
			}
		}
	}

	private: static void ShowSolution(SolutionGridPanel^ panel, const matrix& V,
		const SolverParameters& parameters) {
		const int n = (int)parameters.n;
		const int m = (int)parameters.m;
		const double h = parameters.h();
		const double k = parameters.k();

		cli::array<double, 2>^ cells = gcnew cli::array<double, 2>(m + 1, n + 1);
		for (int j = 0; j <= m; j++) {
			for (int i = 0; i <= n; i++) {
				cells[m - j, i] = ceil(V[j][i] * 1000) / 1000;
			}
		}

		cli::array<double>^ columnValues = gcnew cli::array<double>(n + 1);
		for (int i = 0; i <= n; i++) {
			columnValues[i] = floor((parameters.a + i * h) * 1000) / 1000;
		}

		cli::array<double>^ rowValues = gcnew cli::array<double>(m + 1);
		for (int j = 0; j <= m; j++) {
			rowValues[j] = floor((parameters.c + (m - j) * k) * 1000) / 1000;
		}

		panel->ShowSolution(cells, columnValues, rowValues);
	}

	private: void DisplayResultOnMessageBox(AlgorithmView^ view) {
		String^ message = view->Name + L" алгоритм завершил работу\n\n";
		message += L"Для решения тестовой задачи использована сетка с числом\n\n";
		message += L"разбиений по x: n = " + numericUpDown1->Text + L" и числом разбиений по y: m = " + numericUpDown2->Text + "\n\n";
		message += L"Критерий выхода из метода по точности: eps = " + numericUpDown4->Text + "\n\n";
		message += L"На решение было затрачено: N = " + view->StepCount + L" итерации\n\n";
		message += L"Достигнутая точность метода = " + RoundResult(view->Accuracy) + "\n\n";
		message += L"Чебышевская норма невязки СЛАУ: ||r|| = " + RoundResult(view->DiscMax) + "\n\n";
		message += L"Общая погрешность задачи: " + RoundResult(view->Error) + "\n\n";
		message += L"Общее время выполнения итерационного процесса: \n" + view->Runtime + L" секунд\n\n";

		resultMessage->Show();
		resultMessage->label1->Text = message;
	}

	private: void RunAlgorithm(AlgorithmView^ view) {
		view->RunPanel->EnableResultButtons();
		resultMessage->Hide();

		SolverParameters parameters = ReadSolverParameters();

		progressForm->Show();
		progressForm->SetStatus(L"Вычисление");
		progressForm->progressBar1->Value = 0;
		progressForm->progressBar1->Maximum = parameters.maxSteps;
		FormProgressSink progress(progressForm, parameters.maxSteps);

		SolverResult result = view->IsParallel ? SolveParallel(parameters, progress)
			: SolveSerial(parameters, progress);

		progressForm->progressBar1->Value = parameters.maxSteps;

		if (result.exactSolution) {
			String^ mess = L"Норма невязки меньше параметра " + BETHA
				+ L"\n Считается, что найдено точное решение разностной схемы";
			MessageBox::Show(mess, L"Найдено точное решение разностной схемы", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}

		view->StepCount = result.stepCount;
		view->Accuracy = result.accuracy;
		view->DiscMax = result.discMax;
		view->Error = result.error;
		view->Runtime = result.runtime;
		view->SlaeAccuracy = result.slaeAccuracy;
		view->PlotTitle = view->PlotTitlePrefix + L"\nСетка (" + numericUpDown1->Text
			+ L", " + numericUpDown2->Text + L")";

		view->ResultPanel->ShowResult(view->StepCount, view->Accuracy, view->Error,
			view->DiscMax, view->SlaeAccuracy, view->Runtime);

		progressForm->SetStatus(L"Построение таблицы");
		ShowSolution(view->GridPanel, result.V, parameters);

		String^ fileName = view->FileName;
		WriteSolutionFile(result.V, msclr::interop::marshal_as<std::string>(fileName), parameters);

		progressForm->Hide();

		DisplayResultOnMessageBox(view);
	}

	private: System::Void serialRunRequested(System::Object^ sender, System::EventArgs^ e) {
		RunAlgorithm(serialView);
	}
	private: System::Void serialSummaryRequested(System::Object^ sender, System::EventArgs^ e) {
		DisplayResultOnMessageBox(serialView);
	}
	private: System::Void serialPlotRequested(System::Object^ sender, System::EventArgs^ e) {
		PlotLauncher::Run(serialView->FileName, serialView->PlotTitle);
	}
	private: System::Void parallelRunRequested(System::Object^ sender, System::EventArgs^ e) {
		RunAlgorithm(parallelView);
	}
	private: System::Void parallelSummaryRequested(System::Object^ sender, System::EventArgs^ e) {
		DisplayResultOnMessageBox(parallelView);
	}
	private: System::Void parallelPlotRequested(System::Object^ sender, System::EventArgs^ e) {
		PlotLauncher::Run(parallelView->FileName, parallelView->PlotTitle);
	}
	};

};
