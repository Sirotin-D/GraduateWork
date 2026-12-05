#pragma once
#include "Solver.h"
#include "PlotLauncher.h"
#include "FormProgressSink.h"
#include "NumberFormat.h"
#include "AlgorithmView.h"
#include "SolutionFile.h"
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
		literal String^ SummaryTemplate =
			L"{0} алгоритм завершил работу\n\n"
			L"Для решения тестовой задачи использована сетка с числом\n\n"
			L"разбиений по x: n = {1} и числом разбиений по y: m = {2}\n\n"
			L"Критерий выхода из метода по точности: eps = {3}\n\n"
			L"На решение было затрачено: N = {4} итерации\n\n"
			L"Достигнутая точность метода = {5}\n\n"
			L"Чебышевская норма невязки СЛАУ: ||r|| = {6}\n\n"
			L"Общая погрешность задачи: {7}\n\n"
			L"Общее время выполнения итерационного процесса: \n{8} секунд\n\n";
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
	private: System::Windows::Forms::Panel^ resultsPanel;
	private: System::Windows::Forms::Panel^ inputPanel;
	private: System::Windows::Forms::Label^ gridXLabel;
	private: System::Windows::Forms::PictureBox^ problemImage;
	private: System::Windows::Forms::NumericUpDown^ threadsInput;
	private: System::Windows::Forms::Label^ threadsLabel;
	private: System::Windows::Forms::NumericUpDown^ epsInput;
	private: System::Windows::Forms::NumericUpDown^ maxStepsInput;
	private: System::Windows::Forms::NumericUpDown^ gridYInput;
	private: System::Windows::Forms::NumericUpDown^ gridXInput;
	private: System::Windows::Forms::Label^ epsLabel;
	private: System::Windows::Forms::Label^ maxStepsLabel;
	private: System::Windows::Forms::Label^ gridYLabel;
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
			this->resultsPanel = (gcnew System::Windows::Forms::Panel());
			this->parallelResultPanel = (gcnew GraduateWork::AlgorithmResultPanel());
			this->serialResultPanel = (gcnew GraduateWork::AlgorithmResultPanel());
			this->inputPanel = (gcnew System::Windows::Forms::Panel());
			this->parallelRunPanel = (gcnew GraduateWork::AlgorithmRunPanel());
			this->serialRunPanel = (gcnew GraduateWork::AlgorithmRunPanel());
			this->problemImage = (gcnew System::Windows::Forms::PictureBox());
			this->threadsInput = (gcnew System::Windows::Forms::NumericUpDown());
			this->threadsLabel = (gcnew System::Windows::Forms::Label());
			this->epsInput = (gcnew System::Windows::Forms::NumericUpDown());
			this->maxStepsInput = (gcnew System::Windows::Forms::NumericUpDown());
			this->gridYInput = (gcnew System::Windows::Forms::NumericUpDown());
			this->gridXInput = (gcnew System::Windows::Forms::NumericUpDown());
			this->epsLabel = (gcnew System::Windows::Forms::Label());
			this->maxStepsLabel = (gcnew System::Windows::Forms::Label());
			this->gridYLabel = (gcnew System::Windows::Forms::Label());
			this->gridXLabel = (gcnew System::Windows::Forms::Label());
			this->resultsPanel->SuspendLayout();
			this->inputPanel->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->problemImage))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsInput))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->epsInput))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->maxStepsInput))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridYInput))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridXInput))->BeginInit();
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
			// resultsPanel
			// 
			this->resultsPanel->BackColor = System::Drawing::Color::DarkGray;
			this->resultsPanel->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->resultsPanel->Controls->Add(this->parallelResultPanel);
			this->resultsPanel->Controls->Add(this->serialResultPanel);
			this->resultsPanel->Location = System::Drawing::Point(460, 0);
			this->resultsPanel->Name = L"resultsPanel";
			this->resultsPanel->Size = System::Drawing::Size(860, 270);
			this->resultsPanel->TabIndex = 2;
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
			// inputPanel
			// 
			this->inputPanel->BackColor = System::Drawing::Color::LightGray;
			this->inputPanel->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->inputPanel->Controls->Add(this->parallelRunPanel);
			this->inputPanel->Controls->Add(this->serialRunPanel);
			this->inputPanel->Controls->Add(this->problemImage);
			this->inputPanel->Controls->Add(this->threadsInput);
			this->inputPanel->Controls->Add(this->threadsLabel);
			this->inputPanel->Controls->Add(this->epsInput);
			this->inputPanel->Controls->Add(this->maxStepsInput);
			this->inputPanel->Controls->Add(this->gridYInput);
			this->inputPanel->Controls->Add(this->gridXInput);
			this->inputPanel->Controls->Add(this->epsLabel);
			this->inputPanel->Controls->Add(this->maxStepsLabel);
			this->inputPanel->Controls->Add(this->gridYLabel);
			this->inputPanel->Controls->Add(this->gridXLabel);
			this->inputPanel->Location = System::Drawing::Point(0, 0);
			this->inputPanel->Name = L"inputPanel";
			this->inputPanel->RightToLeft = System::Windows::Forms::RightToLeft::No;
			this->inputPanel->Size = System::Drawing::Size(448, 890);
			this->inputPanel->TabIndex = 1;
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
			// problemImage
			// 
			this->problemImage->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"problemImage.Image")));
			this->problemImage->Location = System::Drawing::Point(8, 8);
			this->problemImage->Name = L"problemImage";
			this->problemImage->Size = System::Drawing::Size(405, 160);
			this->problemImage->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->problemImage->TabIndex = 0;
			this->problemImage->TabStop = false;
			// 
			// threadsInput
			// 
			this->threadsInput->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->threadsInput->Location = System::Drawing::Point(296, 337);
			this->threadsInput->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 8, 0, 0, 0 });
			this->threadsInput->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->threadsInput->Name = L"threadsInput";
			this->threadsInput->Size = System::Drawing::Size(102, 22);
			this->threadsInput->TabIndex = 9;
			this->threadsInput->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
			// 
			// threadsLabel
			// 
			this->threadsLabel->AutoSize = true;
			this->threadsLabel->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->threadsLabel->Location = System::Drawing::Point(5, 324);
			this->threadsLabel->Name = L"threadsLabel";
			this->threadsLabel->Size = System::Drawing::Size(247, 32);
			this->threadsLabel->TabIndex = 8;
			this->threadsLabel->Text = L"Число потоков \r\n(для параллельного алгоритма)\r\n";
			// 
			// epsInput
			// 
			this->epsInput->DecimalPlaces = 8;
			this->epsInput->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->epsInput->Location = System::Drawing::Point(249, 293);
			this->epsInput->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 327680 });
			this->epsInput->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 983040 });
			this->epsInput->Name = L"epsInput";
			this->epsInput->Size = System::Drawing::Size(149, 22);
			this->epsInput->TabIndex = 7;
			this->epsInput->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 524288 });
			// 
			// maxStepsInput
			// 
			this->maxStepsInput->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->maxStepsInput->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100, 0, 0, 0 });
			this->maxStepsInput->Location = System::Drawing::Point(249, 251);
			this->maxStepsInput->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 50000, 0, 0, 0 });
			this->maxStepsInput->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->maxStepsInput->Name = L"maxStepsInput";
			this->maxStepsInput->Size = System::Drawing::Size(149, 22);
			this->maxStepsInput->TabIndex = 6;
			this->maxStepsInput->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1000, 0, 0, 0 });
			// 
			// gridYInput
			// 
			this->gridYInput->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->gridYInput->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10, 0, 0, 0 });
			this->gridYInput->Location = System::Drawing::Point(249, 212);
			this->gridYInput->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5000, 0, 0, 0 });
			this->gridYInput->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
			this->gridYInput->Name = L"gridYInput";
			this->gridYInput->Size = System::Drawing::Size(149, 22);
			this->gridYInput->TabIndex = 5;
			this->gridYInput->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 200, 0, 0, 0 });
			// 
			// gridXInput
			// 
			this->gridXInput->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9.5F));
			this->gridXInput->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10, 0, 0, 0 });
			this->gridXInput->Location = System::Drawing::Point(249, 181);
			this->gridXInput->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5000, 0, 0, 0 });
			this->gridXInput->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
			this->gridXInput->Name = L"gridXInput";
			this->gridXInput->Size = System::Drawing::Size(149, 22);
			this->gridXInput->TabIndex = 4;
			this->gridXInput->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 200, 0, 0, 0 });
			// 
			// epsLabel
			// 
			this->epsLabel->AutoSize = true;
			this->epsLabel->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->epsLabel->Location = System::Drawing::Point(5, 281);
			this->epsLabel->Name = L"epsLabel";
			this->epsLabel->Size = System::Drawing::Size(193, 32);
			this->epsLabel->TabIndex = 3;
			this->epsLabel->Text = L"Критерий выхода\r\nметода по точности, eps";
			// 
			// maxStepsLabel
			// 
			this->maxStepsLabel->AutoSize = true;
			this->maxStepsLabel->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->maxStepsLabel->Location = System::Drawing::Point(5, 239);
			this->maxStepsLabel->Name = L"maxStepsLabel";
			this->maxStepsLabel->Size = System::Drawing::Size(193, 32);
			this->maxStepsLabel->TabIndex = 2;
			this->maxStepsLabel->Text = L"Максимальное число \r\n итераций метода, Nmax";
			// 
			// gridYLabel
			// 
			this->gridYLabel->AutoSize = true;
			this->gridYLabel->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->gridYLabel->Location = System::Drawing::Point(5, 212);
			this->gridYLabel->Name = L"gridYLabel";
			this->gridYLabel->Size = System::Drawing::Size(190, 16);
			this->gridYLabel->TabIndex = 1;
			this->gridYLabel->Text = L"Разбиение сетки по y, m";
			// 
			// gridXLabel
			// 
			this->gridXLabel->AutoSize = true;
			this->gridXLabel->Font = (gcnew System::Drawing::Font(L"Georgia", 9.5F, System::Drawing::FontStyle::Bold));
			this->gridXLabel->Location = System::Drawing::Point(5, 181);
			this->gridXLabel->Name = L"gridXLabel";
			this->gridXLabel->Size = System::Drawing::Size(185, 16);
			this->gridXLabel->TabIndex = 0;
			this->gridXLabel->Text = L"Разбиение сетки по x, n";
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1320, 890);
			this->Controls->Add(this->parallelGridPanel);
			this->Controls->Add(this->serialGridPanel);
			this->Controls->Add(this->resultsPanel);
			this->Controls->Add(this->inputPanel);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MaximizeBox = false;
			this->Name = L"MainForm";
			this->Text = L"Задача Дирихле для уравнения Пуассона. Метод сопряжённых градиентов. Последовател"
				L"ьная и параллельная реализация";
			this->resultsPanel->ResumeLayout(false);
			this->inputPanel->ResumeLayout(false);
			this->inputPanel->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->problemImage))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->threadsInput))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->epsInput))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->maxStepsInput))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridYInput))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridXInput))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion

	private: SolverParameters ReadSolverParameters() {
		SolverParameters parameters;
		parameters.n = Convert::ToInt32(gridXInput->Text);
		parameters.m = Convert::ToInt32(gridYInput->Text);
		parameters.maxSteps = Convert::ToInt32(maxStepsInput->Text);
		parameters.eps = Convert::ToDouble(epsInput->Text);
		parameters.threads = Convert::ToInt32(threadsInput->Text);
		return parameters;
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
		resultMessage->ShowMessage(String::Format(SummaryTemplate,
			gcnew cli::array<Object^> {
				view->Name, gridXInput->Text, gridYInput->Text, epsInput->Text,
				view->StepCount, RoundResult(view->Accuracy), RoundResult(view->DiscMax),
				RoundResult(view->Error), view->Runtime
			}));
	}

	private: static void ShowExactSolutionMessage() {
		String^ mess = L"Норма невязки меньше параметра " + BETHA
			+ L"\n Считается, что найдено точное решение разностной схемы";
		MessageBox::Show(mess, L"Найдено точное решение разностной схемы", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}

	private: SolverResult Compute(AlgorithmView^ view, const SolverParameters& parameters) {
		progressForm->Show();
		progressForm->SetStatus(L"Вычисление");
		progressForm->Start(parameters.maxSteps);
		FormProgressSink progress(progressForm);

		SolverResult result = view->IsParallel ? SolveParallel(parameters, progress)
			: SolveSerial(parameters, progress);

		progressForm->Finish();
		return result;
	}

	private: void Publish(AlgorithmView^ view, const SolverResult& result,
		const SolverParameters& parameters) {
		view->StepCount = result.stepCount;
		view->Accuracy = result.accuracy;
		view->DiscMax = result.discMax;
		view->Error = result.error;
		view->Runtime = result.runtime;
		view->SlaeAccuracy = result.slaeAccuracy;
		view->PlotTitle = view->PlotTitlePrefix + L"\nСетка (" + gridXInput->Text
			+ L", " + gridYInput->Text + L")";

		view->ResultPanel->ShowResult(view->StepCount, view->Accuracy, view->Error,
			view->DiscMax, view->SlaeAccuracy, view->Runtime);

		progressForm->SetStatus(L"Построение таблицы");
		ShowSolution(view->GridPanel, result.V, parameters);

		SolutionFile::Write(result.V, view->FileName, parameters);

		progressForm->Hide();
	}

	private: void RunAlgorithm(AlgorithmView^ view) {
		view->RunPanel->EnableResultButtons();
		resultMessage->Hide();

		SolverParameters parameters = ReadSolverParameters();
		SolverResult result = Compute(view, parameters);

		if (result.exactSolution) {
			ShowExactSolutionMessage();
		}

		Publish(view, result, parameters);
		DisplayResultOnMessageBox(view);
	}

	private: System::Void serialRunRequested(System::Object^ sender, System::EventArgs^ e) {
		RunAlgorithm(serialView);
	}
	private: System::Void serialSummaryRequested(System::Object^ sender, System::EventArgs^ e) {
		DisplayResultOnMessageBox(serialView);
	}
	private: System::Void serialPlotRequested(System::Object^ sender, System::EventArgs^ e) {
		PlotLauncher::Run(SolutionFile::PathOf(serialView->FileName), serialView->PlotTitle);
	}
	private: System::Void parallelRunRequested(System::Object^ sender, System::EventArgs^ e) {
		RunAlgorithm(parallelView);
	}
	private: System::Void parallelSummaryRequested(System::Object^ sender, System::EventArgs^ e) {
		DisplayResultOnMessageBox(parallelView);
	}
	private: System::Void parallelPlotRequested(System::Object^ sender, System::EventArgs^ e) {
		PlotLauncher::Run(SolutionFile::PathOf(parallelView->FileName), parallelView->PlotTitle);
	}
	};

};
