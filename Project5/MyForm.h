#include <cstdlib>
#include <ctime>
#pragma once

namespace LabStack {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			srand((unsigned int)time(0));

			// Створення стека
			myStack = gcnew System::Collections::Generic::Stack<int>();

			textBoxSize->Text = "10";
		}

	protected:
		~MyForm()
		{
			if (components) delete components;
		}

		// Змінні
	private: System::Collections::Generic::Stack<int>^ myStack;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ textBoxSize;
	private: System::Windows::Forms::ListBox^ listBoxStack;
	private: System::Windows::Forms::Button^ buttonAdd;
	private: System::Windows::Forms::Button^ buttonPop;
	private: System::Windows::Forms::Button^ buttonCalc;
	private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->label1 = (gcnew System::Windows::Forms::Label());
			   this->textBoxSize = (gcnew System::Windows::Forms::TextBox());
			   this->listBoxStack = (gcnew System::Windows::Forms::ListBox());
			   this->buttonAdd = (gcnew System::Windows::Forms::Button());
			   this->buttonPop = (gcnew System::Windows::Forms::Button());
			   this->buttonCalc = (gcnew System::Windows::Forms::Button());
			   this->SuspendLayout();

			   this->label1->AutoSize = true;
			   this->label1->Location = System::Drawing::Point(20, 20);
			   this->label1->Name = L"label1";
			   this->label1->Size = System::Drawing::Size(90, 16);
			   this->label1->Text = L"Розмір стека:";

			   this->textBoxSize->Location = System::Drawing::Point(120, 20);
			   this->textBoxSize->Name = L"textBoxSize";
			   this->textBoxSize->Size = System::Drawing::Size(60, 22);

			   this->listBoxStack->FormattingEnabled = true;
			   this->listBoxStack->ItemHeight = 16;
			   this->listBoxStack->Location = System::Drawing::Point(24, 60);
			   this->listBoxStack->Name = L"listBoxStack";
			   this->listBoxStack->Size = System::Drawing::Size(186, 260);

			   this->buttonAdd->Location = System::Drawing::Point(240, 60);
			   this->buttonAdd->Name = L"buttonAdd";
			   this->buttonAdd->Size = System::Drawing::Size(140, 40);
			   this->buttonAdd->Text = L"Додати елемент";
			   this->buttonAdd->UseVisualStyleBackColor = true;
			   this->buttonAdd->Click += gcnew System::EventHandler(this, &MyForm::buttonAdd_Click);

			   this->buttonPop->Location = System::Drawing::Point(240, 110);
			   this->buttonPop->Name = L"buttonPop";
			   this->buttonPop->Size = System::Drawing::Size(140, 40);
			   this->buttonPop->Text = L"Видалити";
			   this->buttonPop->UseVisualStyleBackColor = true;
			   this->buttonPop->Click += gcnew System::EventHandler(this, &MyForm::buttonPop_Click);

			   this->buttonCalc->Location = System::Drawing::Point(240, 160);
			   this->buttonCalc->Name = L"buttonCalc";
			   this->buttonCalc->Size = System::Drawing::Size(140, 40);
			   this->buttonCalc->Text = L"Середнє арифм.";
			   this->buttonCalc->UseVisualStyleBackColor = true;
			   this->buttonCalc->Click += gcnew System::EventHandler(this, &MyForm::buttonCalc_Click);

			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(420, 350);
			   this->Controls->Add(this->buttonCalc);
			   this->Controls->Add(this->buttonPop);
			   this->Controls->Add(this->buttonAdd);
			   this->Controls->Add(this->listBoxStack);
			   this->Controls->Add(this->textBoxSize);
			   this->Controls->Add(this->label1);
			   this->Name = L"MyForm";
			   this->Text = L"Робота зі Стеком";
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

		   // 1. Додати
	private: System::Void buttonAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		int size;
		try {
			size = Convert::ToInt32(textBoxSize->Text);
		}
		catch (Exception^ ex) { return; }

		if (myStack->Count < size)
		{
			int randomValue = rand() % 100;
			myStack->Push(randomValue);
			listBoxStack->Items->Insert(0, randomValue.ToString());
		}
		else
		{
			MessageBox::Show("Ліміт чисел!", "Інформація");
		}
	}

		   // 2. Видалити
	private: System::Void buttonPop_Click(System::Object^ sender, System::EventArgs^ e) {
		if (myStack->Count > 0)
		{
			myStack->Pop();
			listBoxStack->Items->Clear();
			for each (int value in myStack) {
				listBoxStack->Items->Add(value.ToString());
			}
		}
		else
		{
			MessageBox::Show("Стек порожній!", "Помилка");
		}
	}

		   // 3. Середнє арифметичне
	private: System::Void buttonCalc_Click(System::Object^ sender, System::EventArgs^ e) {
		if (myStack->Count == 0) {
			MessageBox::Show("Стек порожній.", "Помилка");
			return;
		}

		double sum = 0;
		for each (int value in myStack) {
			sum += value;
		}
		double average = sum / myStack->Count;

		MessageBox::Show("Середнє арифметичне: " + average.ToString("F2"), "Результат");
	}
	};
}