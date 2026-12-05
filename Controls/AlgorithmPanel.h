#pragma once

namespace GraduateWork {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

	public ref class AlgorithmPanel abstract : public System::Windows::Forms::GroupBox
	{
	public:
		property Color AccentColor
		{
			Color get() { return accent; }
			void set(Color value)
			{
				accent = value;
				this->BackColor = value;
				ApplyAccent(value);
			}
		}

	protected:
		virtual void ApplyAccent(Color value) { }

	private:
		Color accent;
	};
}
