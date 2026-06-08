#include <iostream>
#include <cstdlib>
using namespace std;

struct No {
	int dado;
	No *prox;
};

struct Fila {
	No *ini;
	No *fim;
};

Fila* init() {
	Fila *f = new Fila;
	f->ini = NULL;
	f->fim = NULL;
	return f;
}

int isEmpty(Fila *f) {
	return (f->ini == NULL);
}

int count(Fila *f) {
	int k = 0;
	No *no;
	no = f->ini;
	while (no != NULL) {
		++k;
		no = no->prox;
	}
	return k;
}

void print(Fila *f) {
	No *no;
	no = f->ini;
	while (no != NULL) {
		cout << no->dado << endl;
		no = no->prox;
	}
}

void enqueue(Fila *f, int v) {
	No *no = new No;
	no->dado = v;
	no->prox = NULL;
	if (isEmpty(f)) {
		f->ini = no;
	}
	else
	{
		f->fim->prox = no;
	}
	f->fim = no;
}

int dequeue(Fila *f) {
	int ret;
	if (isEmpty(f)) {
		ret = -1;
	}
	else
	{
		No *no = f->ini;
		ret = no->dado;
		f->ini = no->prox;
		if (f->ini == NULL) {
			f->fim = NULL;
		}
		free(no);
	}
	return ret;
}

void freeFila(Fila *f) {
	No *no;
	no = f->ini;
	while (no != NULL) {
		No *temp = no->prox;
		free(no);
		no = temp;
	}
	free(f);
}

int main(int argc, char** argv) {
	Fila *senhasGeradas  = init();
	Fila *senhasAtendidas = init();

	int proximaSenha = 1;
	int opcao = -1;

	do {
		system("cls");

		cout << "Senhas aguardando: " << count(senhasGeradas) << endl;
		cout << "0. Sair | 1. Gerar senha | 2. Realizar atendimento" << endl;
		cout << "Opcao: ";

		if (!(cin >> opcao)) {
			cin.clear();
			cin.ignore(1000, '\n');
			opcao = -1;
		}

		system("cls");

		if (opcao == 0) {
			if (!isEmpty(senhasGeradas)) {
				cout << "Ainda ha " << count(senhasGeradas) << " senha(s) aguardando. Encerre os atendimentos antes de sair." << endl;
				system("pause");
			}
		}
		else if (opcao == 1) {
			enqueue(senhasGeradas, proximaSenha);
			cout << "Senha gerada: " << proximaSenha << endl;
			++proximaSenha;
			system("pause");
		}
		else if (opcao == 2) {
			if (isEmpty(senhasGeradas)) {
				cout << "Nenhuma senha aguardando." << endl;
			}
			else
			{
				int senha = dequeue(senhasGeradas);
				enqueue(senhasAtendidas, senha);
				cout << "Atendendo senha: " << senha << endl;
			}
			system("pause");
		}
		else {
			cout << "Opcao invalida." << endl;
			system("pause");
		}

	} while (opcao != 0 || !isEmpty(senhasGeradas));

	system("cls");
	cout << "Atendimentos realizados: " << count(senhasAtendidas) << endl;
	system("pause");

	freeFila(senhasGeradas);
	freeFila(senhasAtendidas);

	return 0;
}
