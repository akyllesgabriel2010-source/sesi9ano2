#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <algorithm>

using namespace std;

struct Cliente {
    int codigo;
    string nome, telefone;
    bool ativo;
};

struct Plano {
    int codigo;
    string nome;
    double valor;
    string beneficios;
};

struct Matricula {
    int codigoCliente, codigoPlano;
    string dataInicio;
};

struct Pagamento {
    int codigoCliente, mes, ano;
    double valor;
    string vencimento;
    bool quitado;
    string dataPagamento;
};

struct Exercicio {
    string nome;
    int series, repeticoes;
    double carga;
    string observacoes;
};

struct Ficha {
    int codigoCliente;
    char treino;
    vector<Exercicio> exercicios;
};

vector<Cliente> clientes;
vector<Plano> planos;
vector<Matricula> matriculas;
vector<Pagamento> pagamentos;
vector<Ficha> fichas;

string lerTexto(const string& mensagem) {
    string valor;
    do {
        cout << mensagem;
        getline(cin, valor);
        if (valor.empty()) cout << "Campo obrigatorio. Tente novamente.\n";
    } while (valor.empty());
    return valor;
}

int lerInteiro(const string& mensagem) {
    string linha;
    int valor;
    while (true) {
        cout << mensagem;
        getline(cin, linha);
        stringstream ss(linha);
        char sobra;
        if (ss >> valor && !(ss >> sobra)) return valor;
        cout << "Digite um numero inteiro valido.\n";
    }
}

double lerDouble(const string& mensagem, bool permitirZero = false) {
    string linha;
    double valor;
    while (true) {
        cout << mensagem;
        getline(cin, linha);
        replace(linha.begin(), linha.end(), ',', '.');
        stringstream ss(linha);
        char sobra;
        if (ss >> valor && !(ss >> sobra) &&
            (permitirZero ? valor >= 0 : valor > 0)) return valor;
        cout << (permitirZero ? "Digite um valor nao negativo.\n" :
                                  "Digite um valor maior que zero.\n");
    }
}

bool dataValida(const string& data) {
    if (data.size() != 10 || data[2] != '/' || data[5] != '/') return false;
    if (!isdigit(data[0]) || !isdigit(data[1]) ||
        !isdigit(data[3]) || !isdigit(data[4]) ||
        !isdigit(data[6]) || !isdigit(data[7]) ||
        !isdigit(data[8]) || !isdigit(data[9])) return false;

    int dia = stoi(data.substr(0, 2));
    int mes = stoi(data.substr(3, 2));
    int ano = stoi(data.substr(6, 4));
    if (ano < 1900 || mes < 1 || mes > 12 || dia < 1) return false;

    int diasMes[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool bissexto = (ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0));
    if (bissexto) diasMes[1] = 29;
    return dia <= diasMes[mes - 1];
}

string lerData(const string& mensagem) {
    while (true) {
        string data = lerTexto(mensagem);
        if (dataValida(data)) return data;
        cout << "Data invalida. Use DD/MM/AAAA.\n";
    }
}

bool codigoClienteExiste(int codigo) {
    for (const auto& c : clientes)
        if (c.codigo == codigo) return true;
    return false;
}

bool codigoPlanoExiste(int codigo) {
    for (const auto& p : planos)
        if (p.codigo == codigo) return true;
    return false;
}

int indiceCliente(int codigo) {
    for (int i = 0; i < (int)clientes.size(); i++)
        if (clientes[i].codigo == codigo) return i;
    return -1;
}

int indicePagamento(int codigo, int mes, int ano) {
    for (int i = 0; i < (int)pagamentos.size(); i++)
        if (pagamentos[i].codigoCliente == codigo &&
            pagamentos[i].mes == mes && pagamentos[i].ano == ano) return i;
    return -1;
}

void salvarDados() {
    ofstream arq;

    arq.open("clientes.txt");
    for (const auto& c : clientes)
        arq << c.codigo << ' ' << quoted(c.nome) << ' '
            << quoted(c.telefone) << ' ' << c.ativo << '\n';
    if (!arq) { cout << "Erro ao salvar clientes.\n"; return; }
    arq.close();

    arq.open("planos.txt");
    for (const auto& p : planos)
        arq << p.codigo << ' ' << quoted(p.nome) << ' '
            << p.valor << ' ' << quoted(p.beneficios) << '\n';
    if (!arq) { cout << "Erro ao salvar planos.\n"; return; }
    arq.close();

    arq.open("matriculas.txt");
    for (const auto& m : matriculas)
        arq << m.codigoCliente << ' ' << m.codigoPlano << ' '
            << quoted(m.dataInicio) << '\n';
    if (!arq) { cout << "Erro ao salvar matriculas.\n"; return; }
    arq.close();

    arq.open("pagamentos.txt");
    for (const auto& p : pagamentos)
        arq << p.codigoCliente << ' ' << p.mes << ' ' << p.ano << ' '
            << p.valor << ' ' << quoted(p.vencimento) << ' '
            << p.quitado << ' ' << quoted(p.dataPagamento) << '\n';
    if (!arq) { cout << "Erro ao salvar pagamentos.\n"; return; }
    arq.close();

    arq.open("fichas.txt");
    for (const auto& f : fichas) {
        arq << f.codigoCliente << ' ' << f.treino << ' '
            << f.exercicios.size() << '\n';
        for (const auto& e : f.exercicios)
            arq << quoted(e.nome) << ' ' << e.series << ' '
                << e.repeticoes << ' ' << e.carga << ' '
                << quoted(e.observacoes) << '\n';
    }
    if (!arq) { cout << "Erro ao salvar fichas.\n"; return; }
    arq.close();

    cout << "Dados salvos com sucesso!\n";
}

void carregarDados() {
    ifstream arq;

    arq.open("clientes.txt");
    Cliente c;
    while (arq >> c.codigo >> quoted(c.nome) >> quoted(c.telefone) >> c.ativo)
        clientes.push_back(c);
    arq.close();

    arq.open("planos.txt");
    Plano p;
    while (arq >> p.codigo >> quoted(p.nome) >> p.valor >> quoted(p.beneficios))
        planos.push_back(p);
    arq.close();

    arq.open("matriculas.txt");
    Matricula m;
    while (arq >> m.codigoCliente >> m.codigoPlano >> quoted(m.dataInicio))
        matriculas.push_back(m);
    arq.close();

    arq.open("pagamentos.txt");
    Pagamento pg;
    while (arq >> pg.codigoCliente >> pg.mes >> pg.ano >> pg.valor
               >> quoted(pg.vencimento) >> pg.quitado >> quoted(pg.dataPagamento))
        pagamentos.push_back(pg);
    arq.close();

    arq.open("fichas.txt");
    Ficha f;
    size_t quantidade;
    while (arq >> f.codigoCliente >> f.treino >> quantidade) {
        f.exercicios.clear();
        for (size_t i = 0; i < quantidade; i++) {
            Exercicio e;
            if (!(arq >> quoted(e.nome) >> e.series >> e.repeticoes
                      >> e.carga >> quoted(e.observacoes))) break;
            f.exercicios.push_back(e);
        }
        fichas.push_back(f);
    }
    arq.close();

    // Cria tres planos iniciais somente na primeira execucao.
    if (planos.empty()) {
        planos.push_back({1, "Basico", 79.90, "Musculacao"});
        planos.push_back({2, "Plus", 109.90, "Musculacao e aulas coletivas"});
        planos.push_back({3, "Premium", 149.90, "Acesso completo e acompanhamento"});
    }
}

void listarClientes() {
    cout << "\n--- CLIENTES ---\n";
    if (clientes.empty()) { cout << "Nenhum cliente cadastrado.\n"; return; }
    for (const auto& c : clientes)
        cout << "Codigo: " << c.codigo << " | Nome: " << c.nome
             << " | Telefone: " << c.telefone
             << " | Situacao: " << (c.ativo ? "Ativo" : "Inativo") << '\n';
}

void cadastrarCliente() {
    Cliente c;
    c.codigo = lerInteiro("Codigo do cliente: ");
    if (indiceCliente(c.codigo) != -1) {
        cout << "Esse codigo ja esta cadastrado.\n"; return;
    }
    c.nome = lerTexto("Nome: ");
    c.telefone = lerTexto("Telefone: ");
    c.ativo = true;
    clientes.push_back(c);
    cout << "Cliente cadastrado!\n";
}

void buscarCliente() {
    int codigo = lerInteiro("Codigo do cliente: ");
    int i = indiceCliente(codigo);
    if (i == -1) { cout << "Cliente nao encontrado.\n"; return; }
    const auto& c = clientes[i];
    cout << "Codigo: " << c.codigo << "\nNome: " << c.nome
         << "\nTelefone: " << c.telefone
         << "\nSituacao: " << (c.ativo ? "Ativo" : "Inativo") << '\n';
}

void editarCliente() {
    int codigo = lerInteiro("Codigo do cliente que deseja editar: ");
    int i = indiceCliente(codigo);
    if (i == -1) { cout << "Cliente nao encontrado.\n"; return; }
    clientes[i].nome = lerTexto("Novo nome: ");
    clientes[i].telefone = lerTexto("Novo telefone: ");
    cout << "Cadastro atualizado!\n";
}

void inativarCliente() {
    int codigo = lerInteiro("Codigo do cliente: ");
    int i = indiceCliente(codigo);
    if (i == -1) { cout << "Cliente nao encontrado.\n"; return; }
    if (!clientes[i].ativo) { cout << "Cliente ja esta inativo.\n"; return; }
    clientes[i].ativo = false;
    cout << "Cliente inativado. O historico foi preservado.\n";
}

void menuClientes() {
    int op;
    do {
        cout << "\n--- MENU DE CLIENTES ---\n"
             << "1 - Cadastrar cliente\n2 - Listar clientes\n"
             << "3 - Buscar por codigo\n4 - Editar cliente\n"
             << "5 - Inativar cliente\n0 - Voltar\n";
        op = lerInteiro("Opcao: ");
        switch (op) {
            case 1: cadastrarCliente(); break;
            case 2: listarClientes(); break;
            case 3: buscarCliente(); break;
            case 4: editarCliente(); break;
            case 5: inativarCliente(); break;
            case 0: break;
            default: cout << "Opcao invalida.\n";
        }
    } while (op != 0);
}

void listarPlanos() {
    cout << "\n--- PLANOS POWERFIT ---\n";
    for (const auto& p : planos)
        cout << "Codigo: " << p.codigo << " | " << p.nome
             << " | R$ " << fixed << setprecision(2) << p.valor
             << "\nBeneficios: " << p.beneficios << "\n\n";
}

void cadastrarPlano() {
    Plano p;
    p.codigo = lerInteiro("Codigo do plano: ");
    if (codigoPlanoExiste(p.codigo)) {
        cout << "Codigo ja utilizado.\n"; return;
    }
    p.nome = lerTexto("Nome do plano: ");
    p.valor = lerDouble("Valor mensal: R$ ");
    p.beneficios = lerTexto("Beneficios: ");
    planos.push_back(p);
    cout << "Plano cadastrado!\n";
}

void menuPlanos() {
    int op;
    do {
        cout << "\n--- MENU DE PLANOS ---\n"
             << "1 - Listar planos\n2 - Cadastrar plano\n0 - Voltar\n";
        op = lerInteiro("Opcao: ");
        if (op == 1) listarPlanos();
        else if (op == 2) cadastrarPlano();
        else if (op != 0) cout << "Opcao invalida.\n";
    } while (op != 0);
}

void cadastrarMatricula() {
    int codCliente = lerInteiro("Codigo do cliente: ");
    int i = indiceCliente(codCliente);
    if (i == -1 || !clientes[i].ativo) {
        cout << "Cliente inexistente ou inativo.\n"; return;
    }
    int codPlano = lerInteiro("Codigo do plano: ");
    if (!codigoPlanoExiste(codPlano)) {
        cout << "Plano nao encontrado.\n"; return;
    }
    for (const auto& m : matriculas)
        if (m.codigoCliente == codCliente) {
            cout << "Este cliente ja possui uma matricula registrada.\n"; return;
        }
    string data = lerData("Data de inicio (DD/MM/AAAA): ");
    matriculas.push_back({codCliente, codPlano, data});
    cout << "Matricula realizada!\n";
}

void listarMatriculas() {
    cout << "\n--- MATRICULAS ---\n";
    if (matriculas.empty()) { cout << "Nenhuma matricula.\n"; return; }
    for (const auto& m : matriculas) {
        string nomeCliente = "Desconhecido", nomePlano = "Desconhecido";
        int i = indiceCliente(m.codigoCliente);
        if (i != -1) nomeCliente = clientes[i].nome;
        for (const auto& p : planos)
            if (p.codigo == m.codigoPlano) nomePlano = p.nome;
        cout << "Cliente: " << nomeCliente << " (codigo " << m.codigoCliente
             << ") | Plano: " << nomePlano << " | Inicio: " << m.dataInicio << '\n';
    }
}

void menuMatriculas() {
    int op;
    do {
        cout << "\n--- MENU DE MATRICULAS ---\n"
             << "1 - Nova matricula\n2 - Listar matriculas\n0 - Voltar\n";
        op = lerInteiro("Opcao: ");
        if (op == 1) cadastrarMatricula();
        else if (op == 2) listarMatriculas();
        else if (op != 0) cout << "Opcao invalida.\n";
    } while (op != 0);
}

void cadastrarPagamento() {
    int codigo = lerInteiro("Codigo do cliente: ");
    int i = indiceCliente(codigo);
    if (i == -1) { cout << "Cliente nao encontrado.\n"; return; }
    int mes = lerInteiro("Mes de referencia (1 a 12): ");
    int ano = lerInteiro("Ano de referencia: ");
    if (mes < 1 || mes > 12 || ano < 1900) {
        cout << "Mes ou ano invalido.\n"; return;
    }
    if (indicePagamento(codigo, mes, ano) != -1) {
        cout << "Ja existe pagamento para esse cliente e referencia.\n"; return;
    }
    Pagamento p;
    p.codigoCliente = codigo;
    p.mes = mes;
    p.ano = ano;
    p.valor = lerDouble("Valor: R$ ");
    p.vencimento = lerData("Vencimento (DD/MM/AAAA): ");
    p.quitado = false;
    p.dataPagamento = "-";
    pagamentos.push_back(p);
    cout << "Mensalidade cadastrada como pendente.\n";
}

void listarPagamentos(bool somentePendentes) {
    bool encontrou = false;
    cout << (somentePendentes ? "\n--- PAGAMENTOS PENDENTES ---\n" :
                               "\n--- TODOS OS PAGAMENTOS ---\n");
    for (const auto& p : pagamentos) {
        if (somentePendentes && p.quitado) continue;
        encontrou = true;
        int i = indiceCliente(p.codigoCliente);
        string nome = (i == -1 ? "Desconhecido" : clientes[i].nome);
        cout << "Cliente: " << nome << " | Referencia: "
             << setw(2) << setfill('0') << p.mes << "/" << p.ano
             << setfill(' ') << " | Valor: R$ " << fixed << setprecision(2)
             << p.valor << " | Vencimento: " << p.vencimento
             << " | Situacao: " << (p.quitado ? "Quitado" : "Pendente");
        if (p.quitado) cout << " | Pago em: " << p.dataPagamento;
        cout << '\n';
    }
    if (!encontrou) cout << "Nenhum registro encontrado.\n";
}

void quitarPagamento() {
    int codigo = lerInteiro("Codigo do cliente: ");
    int mes = lerInteiro("Mes de referencia: ");
    int ano = lerInteiro("Ano de referencia: ");
    int i = indicePagamento(codigo, mes, ano);
    if (i == -1) { cout << "Pagamento nao encontrado.\n"; return; }
    if (pagamentos[i].quitado) {
        cout << "Este pagamento ja foi quitado. Nao e possivel quitar novamente.\n";
        return;
    }
    pagamentos[i].quitado = true;
    pagamentos[i].dataPagamento = lerData("Data do pagamento (DD/MM/AAAA): ");
    cout << "Pagamento quitado!\n";
}

void menuPagamentos() {
    int op;
    do {
        cout << "\n--- MENU DE PAGAMENTOS ---\n"
             << "1 - Cadastrar mensalidade\n2 - Listar todos\n"
             << "3 - Consultar pendencias\n4 - Registrar quitacao\n0 - Voltar\n";
        op = lerInteiro("Opcao: ");
        switch (op) {
            case 1: cadastrarPagamento(); break;
            case 2: listarPagamentos(false); break;
            case 3: listarPagamentos(true); break;
            case 4: quitarPagamento(); break;
            case 0: break;
            default: cout << "Opcao invalida.\n";
        }
    } while (op != 0);
}

void criarFicha() {
    int codigo = lerInteiro("Codigo do cliente: ");
    if (!codigoClienteExiste(codigo)) {
        cout << "Cliente nao encontrado.\n"; return;
    }
    string tipo = lerTexto("Identificacao do treino (A, B ou C): ");
    char treino = (char)toupper(tipo[0]);
    if (tipo.size() != 1 || (treino != 'A' && treino != 'B' && treino != 'C')) {
        cout << "Treino invalido.\n"; return;
    }

    Ficha f;
    f.codigoCliente = codigo;
    f.treino = treino;
    int quantidade = lerInteiro("Quantidade de exercicios: ");
    if (quantidade < 1 || quantidade > 30) {
        cout << "Informe uma quantidade entre 1 e 30.\n"; return;
    }

    for (int i = 0; i < quantidade; i++) {
        Exercicio e;
        cout << "\nExercicio " << i + 1 << '\n';
        e.nome = lerTexto("Nome: ");
        e.series = lerInteiro("Series: ");
        e.repeticoes = lerInteiro("Repeticoes: ");
        e.carga = lerDouble("Carga (kg, use 0 se nao aplicavel): ", true);
        cout << "Observacoes (digite - se nao houver): ";
        getline(cin, e.observacoes);
        if (e.series <= 0 || e.repeticoes <= 0) {
            cout << "Series e repeticoes devem ser maiores que zero.\n"; return;
        }
        f.exercicios.push_back(e);
    }
    fichas.push_back(f);
    cout << "Ficha cadastrada!\n";
}

void consultarFichas() {
    int codigo = lerInteiro("Codigo do cliente: ");
    if (!codigoClienteExiste(codigo)) {
        cout << "Cliente nao encontrado.\n"; return;
    }
    bool encontrou = false;
    for (const auto& f : fichas) {
        if (f.codigoCliente != codigo) continue;
        encontrou = true;
        cout << "\nTreino " << f.treino << '\n';
        for (const auto& e : f.exercicios)
            cout << "- " << e.nome << " | " << e.series << " series x "
                 << e.repeticoes << " repeticoes | Carga: " << e.carga
                 << " kg | Observacoes: " << e.observacoes << '\n';
    }
    if (!encontrou) cout << "Nenhuma ficha cadastrada para esse cliente.\n";
}

void menuFichas() {
    int op;
    do {
        cout << "\n--- MENU DE FICHAS ---\n"
             << "1 - Criar ficha\n2 - Consultar fichas\n0 - Voltar\n";
        op = lerInteiro("Opcao: ");
        if (op == 1) criarFicha();
        else if (op == 2) consultarFichas();
        else if (op != 0) cout << "Opcao invalida.\n";
    } while (op != 0);
}

void relatorioClientesAtivos() {
    int total = 0;
    cout << "\n--- CLIENTES ATIVOS ---\n";
    for (const auto& c : clientes)
        if (c.ativo) {
            cout << c.codigo << " - " << c.nome << " - " << c.telefone << '\n';
            total++;
        }
    cout << "Total de clientes ativos: " << total << '\n';
}

void relatorioPendencias() {
    listarPagamentos(true);
}

void relatorioRecebimentos() {
    string inicio = lerData("Data inicial (DD/MM/AAAA): ");
    string fim = lerData("Data final (DD/MM/AAAA): ");

    auto normalizar = [](const string& d) {
        return d.substr(6,4) + d.substr(3,2) + d.substr(0,2);
    };
    if (normalizar(inicio) > normalizar(fim)) {
        cout << "A data inicial deve ser anterior ou igual a final.\n"; return;
    }

    double total = 0;
    cout << "\n--- PAGAMENTOS RECEBIDOS NO PERIODO ---\n";
    for (const auto& p : pagamentos) {
        if (p.quitado && normalizar(p.dataPagamento) >= normalizar(inicio) &&
                         normalizar(p.dataPagamento) <= normalizar(fim)) {
            int i = indiceCliente(p.codigoCliente);
            cout << (i == -1 ? "Cliente desconhecido" : clientes[i].nome)
                 << " | R$ " << fixed << setprecision(2) << p.valor
                 << " | Pago em: " << p.dataPagamento << '\n';
            total += p.valor;
        }
    }
    cout << "TOTAL RECEBIDO: R$ " << fixed << setprecision(2) << total << '\n';
}

void menuRelatorios() {
    int op;
    do {
        cout << "\n--- MENU DE RELATORIOS ---\n"
             << "1 - Clientes ativos\n2 - Pagamentos pendentes\n"
             << "3 - Total recebido em um periodo\n0 - Voltar\n";
        op = lerInteiro("Opcao: ");
        switch (op) {
            case 1: relatorioClientesAtivos(); break;
            case 2: relatorioPendencias(); break;
            case 3: relatorioRecebimentos(); break;
            case 0: break;
            default: cout << "Opcao invalida.\n";
        }
    } while (op != 0);
}

int main() {
    carregarDados();

    int opcao;
    cout << "=====================================\n";
    cout << "          ASIX GIM ACADEMIA          \n";
    cout << "       Sua energia, sua conquista!   \n";
    cout << "=====================================\n";

    do {
        cout << "\n========== MENU PRINCIPAL ==========\n"
             << "1 - Clientes\n"
             << "2 - Planos\n"
             << "3 - Matriculas\n"
             << "4 - Pagamentos\n"
             << "5 - Fichas de exercicios\n"
             << "6 - Relatorios\n"
             << "0 - Salvar e sair\n"
             << "====================================\n";
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: menuClientes(); break;
            case 2: menuPlanos(); break;
            case 3: menuMatriculas(); break;
            case 4: menuPagamentos(); break;
            case 5: menuFichas(); break;
            case 6: menuRelatorios(); break;
            case 0:
                salvarDados();
                cout << "Sistema encerrado. Obrigado por utilizar a ASIX GYM!\n";
                break;
            default:
                cout << "Opcao invalida. Escolha uma opcao do menu.\n";
        }
    } while (opcao != 0);

    return 0;

}

