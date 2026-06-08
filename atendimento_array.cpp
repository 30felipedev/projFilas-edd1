#include <iostream>
#include <cstdlib>
using namespace std;

#define MAX 20

struct Fila {
	int ini;
	int fim;
	int nos[MAX];
};

Fila* init() {
	Fila *f = new Fila;
	f->ini = 0;
	f->fim = 0;
	return f;
}

int isEmpty(Fila *f) {
	return (f->ini == f->fim);
}

int incrementa(int i) {
	return (i==MAX?0:++i);
}

int count(Fila *f) {
	int k = 0;
	int i = f->ini;
	while (i != f->fim) {
		k++;
		i = incrementa(i);
	}
	return k;
}

void print(Fila *f) {
	int i = f->ini;
	while (i != f->fim) {
		cout << f->nos[i] << endl;
		i = incrementa(i);
	}
	cout << "------------" << endl;
}

int enqueue(Fila *f, int v) {
	int podeEnfileirar = (incrementa(f->fim) != f->ini);
	if (podeEnfileirar) {
		f->nos[f->fim] = v;
		f->fim = incrementa(f->fim);
	}
	return podeEnfileirar;
}

int dequeue(Fila *f) {
	int ret;
	if (isEmpty(f)) {
		ret = -1;
	}
	else {
		ret = f->nos[f->ini];
		f->ini = incrementa(f->ini);
	}
	return ret; 
}

void freeFila(Fila *f) {
	free(f);
}

int main(int argc, char** argv) {
	Fila *senhasGeradas   = init();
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
			if (enqueue(senhasGeradas, proximaSenha)) {
				cout << "Senha gerada: " << proximaSenha << endl;
				++proximaSenha;
			}
			else {
				cout << "Fila cheia!" << endl;
			}
			system("pause");
		}
		else if (opcao == 2) {
			if (isEmpty(senhasGeradas)) {
				cout << "Nenhuma senha aguardando." << endl;
			}
			else {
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
