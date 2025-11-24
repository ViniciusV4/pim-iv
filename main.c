// main.c
// Sistema de Gerenciamento - PIM (Linguagem C)
// Compilar: gcc main.c -o pim_system
// (Projeto acadêmico - criptografia simples, persistência em CSV)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h> 

#define USERS_FILE "users.csv"
#define INDUSTRIES_FILE "industrias.csv"
#define PRODUCTION_FILE "producao.csv"
#define REPORTS_DIR "relatorios/"

#define MAX_LINE 512
#define MAX_INPUT 200
#define ID_BUFFER 16

// ---------- UTILIDADES ----------
void clear_stdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void press_enter_to_continue() {
    printf("\nPressione ENTER para continuar...");
    clear_stdin();
}

// Trim newline from fgets
void chomp(char *s) {
    if (!s) return;
    size_t ln = strlen(s);
    if (ln == 0) return;
    if (s[ln-1] == '\n') s[ln-1] = '\0';
}

// Safe fgets wrapper
void get_input(const char* prompt, char* buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    chomp(buffer);
}

// ---------- CRIPTOGRAFIA SIMPLES (Cifra de César) ----------
// desloca dentro do range ASCII imprimível (32..126)
void encrypt_inplace(char *s, int shift) {
    for (int i = 0; s[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 32 && c <= 126) {
            int base = 32;
            int range = 95; // 126 - 32 + 1
            s[i] = (char)( ( (c - base + shift) % range + range) % range + base );
        }
    }
}
void decrypt_inplace(char *s, int shift) {
    encrypt_inplace(s, -shift);
}

// ---------- VERIFICAÇÃO DE EXISTÊNCIA DE ARQUIVOS/PASTAS ----------
int file_exists(const char* filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0; // <--- validação de ponteiro NULL
    fclose(f);
    return 1;
}

// ---------- USUÁRIOS / AUTENTICAÇÃO ----------
int create_default_admin_if_missing() {
    if (file_exists(USERS_FILE)) return 0;
    FILE *f = fopen(USERS_FILE, "a");
    if (!f) return -1;
    char pass[] = "admin123"; // <-- AQUI a senha é criptografada
    encrypt_inplace(pass, 3); // grava no CSV
    fprintf(f, "admin;%s\n", pass);
    fclose(f);
    return 1;
}

int check_credentials(const char *username, const char *password) {
    if (!file_exists(USERS_FILE)) return 0;
    FILE *f = fopen(USERS_FILE, "r");
    if (!f) return 0;
    char line[MAX_LINE];
    char encpass[MAX_INPUT];
    int ok = 0;
    while (fgets(line, sizeof(line), f)) {
        chomp(line);
        if (strlen(line) == 0) continue;
        char *sep = strchr(line, ';');
        if (!sep) continue;
        *sep = '\0';
        char *file_user = line;
        char *file_pass = sep + 1;
        if (strcmp(file_user, username) == 0) {
            strncpy(encpass, file_pass, sizeof(encpass)-1);
            encpass[sizeof(encpass)-1] = '\0';
            decrypt_inplace(encpass, 3);
            if (strcmp(encpass, password) == 0) ok = 1;
            break;
        }
    }
    fclose(f);
    return ok;
}

// ---------- ID GERADOR SIMPLES PARA INDÚSTRIAS ----------
long next_industry_id() {
    // procura maior ID em industrias.csv e retorna +1
    if (!file_exists(INDUSTRIES_FILE)) return 1;
    FILE *f = fopen(INDUSTRIES_FILE, "r");
    if (!f) return 1;
    char line[MAX_LINE];
    long maxid = 0;
    while (fgets(line, sizeof(line), f)) {
        chomp(line);
        if (strlen(line) == 0) continue;
        char copy[MAX_LINE];
        strncpy(copy, line, sizeof(copy)-1);
        copy[sizeof(copy)-1] = '\0';
        char *tok = strtok(copy, ";");
        if (tok) {
            long id = atol(tok);
            if (id > maxid) maxid = id;
        }
    }
    fclose(f);
    return maxid + 1;
}

// ---------- CADASTRO DE INDÚSTRIA ----------
void cadastrar_industria() {
    char responsavel[MAX_INPUT], empresa[MAX_INPUT], cnpj[MAX_INPUT];
    char telefone[MAX_INPUT], email[MAX_INPUT];
    char rua[MAX_INPUT], numero[MAX_INPUT], bairro[MAX_INPUT];
    char cidade[MAX_INPUT], estado[MAX_INPUT], cep[MAX_INPUT], data_abertura[MAX_INPUT];

    printf("\n==== Cadastro de Industria ====\n");
    get_input("Nome do responsavel: ", responsavel, sizeof(responsavel));
    get_input("Nome da empresa: ", empresa, sizeof(empresa));
    get_input("CNPJ: ", cnpj, sizeof(cnpj));
    get_input("Telefone: ", telefone, sizeof(telefone));
    get_input("Email: ", email, sizeof(email));
    get_input("Rua: ", rua, sizeof(rua));
    get_input("Numero: ", numero, sizeof(numero));
    get_input("Bairro: ", bairro, sizeof(bairro));
    get_input("Cidade: ", cidade, sizeof(cidade));
    get_input("Estado: ", estado, sizeof(estado));
    get_input("CEP: ", cep, sizeof(cep));
    get_input("Data de abertura (DD/MM/AAAA): ", data_abertura, sizeof(data_abertura));

    long id = next_industry_id();

    FILE *f = fopen(INDUSTRIES_FILE, "a");
    if (!f) {
        printf("Erro ao abrir arquivo de industrias para escrita.\n");
        return;
    }
    fprintf(f, "%ld;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s\n",
            id, responsavel, empresa, cnpj, telefone, email, rua, numero, bairro, cidade, estado, cep);
    // data_abertura not included in CSV to keep columns stable; optional to add
    fclose(f);
    printf("\nIndustria cadastrada com sucesso! ID gerado: %ld\n", id);
    press_enter_to_continue();
}

// ---------- LISTAR INDÚSTRIAS (básico) ----------
void listar_industrias_brief() {
    if (!file_exists(INDUSTRIES_FILE)) {
        printf("Nenhuma industria cadastrada ainda.\n");
        return;
    }
    FILE *f = fopen(INDUSTRIES_FILE, "r");
    if (!f) {
        printf("Erro ao abrir arquivo de industrias.\n");
        return;
    }
    char line[MAX_LINE];
    printf("\nID  | Empresa\n-------------------------------\n");
    while (fgets(line, sizeof(line), f)) {
        chomp(line);
        if (strlen(line) == 0) continue;
        char copy[MAX_LINE];
        strncpy(copy, line, sizeof(copy)-1);
        copy[sizeof(copy)-1] = '\0';
        char *id = strtok(copy, ";");
        char *responsavel = strtok(NULL, ";");
        char *empresa = strtok(NULL, ";");
        if (id && empresa) {
            printf("%-4s| %s\n", id, empresa);
        }
    }
    fclose(f);
}

// ---------- ATUALIZAÇÃO MENSAL (produção) ----------
void registrar_producao() {
    printf("\n==== Registrar Producao Mensal ====\n");
    listar_industrias_brief();
    char idstr[ID_BUFFER];
    get_input("Informe o ID da industria: ", idstr, sizeof(idstr));
    long id = atol(idstr);
    if (id <= 0) {
        printf("ID invalido.\n");
        press_enter_to_continue();
        return;
    }
    char ano_s[8], mes_s[4], qtd_s[32], custo_s[32];
    get_input("Ano (YYYY): ", ano_s, sizeof(ano_s));
    get_input("Mes (1-12): ", mes_s, sizeof(mes_s));
    get_input("Quantidade de residuos tratados (unidades/toneladas): ", qtd_s, sizeof(qtd_s));
    get_input("Custo estimado (R$): ", custo_s, sizeof(custo_s));

    FILE *f = fopen(PRODUCTION_FILE, "a");
    if (!f) {
        printf("Erro ao abrir arquivo de producao.\n");
        press_enter_to_continue();
        return;
    }
    fprintf(f, "%ld;%s;%s;%s;%s\n", id, ano_s, mes_s, qtd_s, custo_s);
    fclose(f);
    printf("Registro salvo com sucesso.\n");
    press_enter_to_continue();
}

// ---------- GERAR RELATÓRIOS SIMPLES (TXT ou CSV) ----------
void gerar_relatorio_individual() {
    printf("\n==== Relatório Individual ====\n");
    listar_industrias_brief();
    char idstr[ID_BUFFER];
    get_input("Informe o ID da industria: ", idstr, sizeof(idstr));
    long id = atol(idstr);
    if (id <= 0) { 
        printf("ID invalido.\n"); 
        press_enter_to_continue(); 
        return; 
    }

    // Buscar nome da empresa
    char empresa[MAX_INPUT] = "Desconhecida";
    if (file_exists(INDUSTRIES_FILE)) {
        FILE *f = fopen(INDUSTRIES_FILE, "r");
        char line[MAX_LINE];
        while (fgets(line, sizeof(line), f)) {
            chomp(line);
            if (strlen(line) == 0) continue;
            char copy[MAX_LINE];
            strncpy(copy, line, sizeof(copy)-1);
            copy[sizeof(copy)-1] = '\0';
            char *tok = strtok(copy, ";");
            long fid = atol(tok);
            if (fid == id) {
                strtok(NULL, ";"); // responsavel
                char *emp = strtok(NULL, ";");
                if (emp) strncpy(empresa, emp, sizeof(empresa)-1);
                break;
            }
        }
        fclose(f);
    }

    // Ler produção e somar
    if (!file_exists(PRODUCTION_FILE)) {
        printf("Nenhum registro de producao encontrado.\n");
        press_enter_to_continue();
        return;
    }

    FILE *f = fopen(PRODUCTION_FILE, "r");
    char line[MAX_LINE];
    double total_qtd = 0.0;
    double total_cost = 0.0;
    int registros = 0;
    while (fgets(line, sizeof(line), f)) {
        chomp(line);
        if (strlen(line) == 0) continue;
        char copy[MAX_LINE];
        strncpy(copy, line, sizeof(copy)-1);
        copy[sizeof(copy)-1] = '\0';
        char *tok = strtok(copy, ";");
        if (!tok) continue;
        long fid = atol(tok);
        if (fid != id) continue;
        char *ano = strtok(NULL, ";");
        char *mes = strtok(NULL, ";");
        char *qtd = strtok(NULL, ";");
        char *custo = strtok(NULL, ";");
        if (qtd) total_qtd += atof(qtd);
        if (custo) total_cost += atof(custo);
        registros++;
    }
    fclose(f);

    printf("\nRelatorio - Industria: %s (ID %ld)\n", empresa, id);
    printf("Total de registros encontrados: %d\n", registros);
    printf("Total de residuos (soma): %.2f\n", total_qtd);
    printf("Total de custos (soma): R$ %.2f\n", total_cost);

    // Exportar opcionalmente
    char opt[8];
    get_input("\nDeseja exportar relatorio para arquivo? (s/n): ", opt, sizeof(opt));
    if (tolower(opt[0]) == 's') {
        // criar pasta relatorios se necessário
        #ifdef _WIN32
            _mkdir(REPORTS_DIR);
        #else
            mkdir(REPORTS_DIR, 0755);
        #endif

        char format[8];
        get_input("Escolha o formato (txt/csv): ", format, sizeof(format));
        for (int i = 0; format[i]; i++) format[i] = tolower(format[i]);

        char path[256];
        if (strcmp(format, "csv") == 0) {
            snprintf(path, sizeof(path), "%s/relatorio_ind_%ld.csv", REPORTS_DIR, id);
        } else {
            snprintf(path, sizeof(path), "%s/relatorio_ind_%ld.txt", REPORTS_DIR, id);
        }

        FILE *out = fopen(path, "w");
        if (!out) {
            printf("Falha ao criar arquivo de relatorio.\n");
        } else {
            if (strcmp(format, "csv") == 0) {
                fprintf(out, "ID;Empresa;Total_Registros;Total_Residuos;Total_Custos\n");
                fprintf(out, "%ld;%s;%d;%.2f;%.2f\n", id, empresa, registros, total_qtd, total_cost);
            } else {
                fprintf(out, "Relatorio - Industria: %s (ID %ld)\n", empresa, id);
                fprintf(out, "Total de registros encontrados: %d\n", registros);
                fprintf(out, "Total de residuos (soma): %.2f\n", total_qtd);
                fprintf(out, "Total de custos (soma): R$ %.2f\n", total_cost);
            }
            fclose(out);
            printf("Relatorio salvo em: %s\n", path);
        }
    }

    press_enter_to_continue();
}

void gerar_relatorio_global() {
    printf("\n==== Relatorio Global ====\n");
    if (!file_exists(PRODUCTION_FILE) || !file_exists(INDUSTRIES_FILE)) {
        printf("Dados insuficientes para gerar relatorio.\n");
        press_enter_to_continue();
        return;
    }

    // Leitura de industrias para mapear id->cidade
    FILE *fi = fopen(INDUSTRIES_FILE, "r");
    char line[MAX_LINE];
    // Para simplicidade, carregamos até 1000 industrias
    typedef struct {
        long id;
        char empresa[150];
        char cidade[80];
    } IndMap;
    IndMap map[1000];
    int mapcount = 0;
    while (fgets(line, sizeof(line), fi) && mapcount < 1000) {
        chomp(line);
        if (strlen(line) == 0) continue;
        char copy[MAX_LINE];
        strncpy(copy, line, sizeof(copy)-1);
        copy[sizeof(copy)-1] = '\0';
        char *tok = strtok(copy, ";");
        if (!tok) continue;
        map[mapcount].id = atol(tok);
        char *res = strtok(NULL, ";");
        char *emp = strtok(NULL, ";");
        if (emp) strncpy(map[mapcount].empresa, emp, sizeof(map[mapcount].empresa)-1);
        else map[mapcount].empresa[0] = '\0';
        // skip fields to reach cidade (we stored: id;responsavel;empresa;cnpj;telefone;email;rua;numero;bairro;cidade;estado;cep)
        char *p;
        int skip = 0;
        while ((p = strtok(NULL, ";")) && skip < 6) skip++;
        char *cidade = p; // might be city
        if (cidade) strncpy(map[mapcount].cidade, cidade, sizeof(map[mapcount].cidade)-1);
        else map[mapcount].cidade[0] = '\0';
        mapcount++;
    }
    fclose(fi);

    // Agregar por cidade: somar quantidade
    typedef struct {
        char cidade[80];
        double total_qtd;
        double total_cost;
    } CityAgg;
    CityAgg cities[1000];
    int cities_count = 0;

    FILE *fp = fopen(PRODUCTION_FILE, "r");
    while (fgets(line, sizeof(line), fp)) {
        chomp(line);
        if (strlen(line) == 0) continue;
        char copy[MAX_LINE];
        strncpy(copy, line, sizeof(copy)-1);
        copy[sizeof(copy)-1] = '\0';
        char *tok = strtok(copy, ";");
        if (!tok) continue;
        long id = atol(tok);
        char *ano = strtok(NULL, ";"); (void)ano;
        char *mes = strtok(NULL, ";"); (void)mes;
        char *qtd = strtok(NULL, ";");
        char *custo = strtok(NULL, ";");
        double qtdv = qtd ? atof(qtd) : 0.0;
        double costv = custo ? atof(custo) : 0.0;
        // encontrar cidade do id
        char *city = "Desconhecida";
        for (int i = 0; i < mapcount; ++i) {
            if (map[i].id == id) {
                city = map[i].cidade;
                break;
            }
        }
        // agregar
        int found = 0;
        for (int i = 0; i < cities_count; ++i) {
            if (strcmp(cities[i].cidade, city) == 0) {
                cities[i].total_qtd += qtdv;
                cities[i].total_cost += costv;
                found = 1; break;
            }
        }
        if (!found && cities_count < 1000) {
            strncpy(cities[cities_count].cidade, city, sizeof(cities[cities_count].cidade)-1);
            cities[cities_count].total_qtd = qtdv;
            cities[cities_count].total_cost = costv;
            cities_count++;
        }
    }
    fclose(fp);

    // Exibir agregados (orden simples por total_qtd decrescente)
    printf("\nRegiao (cidade) | Total Residuos | Total Custos\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < cities_count; ++i) {
        printf("%-15s | %10.2f | R$ %10.2f\n", cities[i].cidade, cities[i].total_qtd, cities[i].total_cost);
    }
    press_enter_to_continue();
}

// ---------- MENU PRINCIPAL ----------
void menu_principal() {
    while (1) {
        printf("\n==== Sistema - Startup Solucoes Ambientais ====\n");
        printf("1. Cadastrar industria\n");
        printf("2. Registrar producao mensal\n");
        printf("3. Relatorio individual\n");
        printf("4. Relatorio global\n");
        printf("5. Listar industrias (breve)\n");
        printf("6. Sair\n");
        char opt[8];
        get_input("Escolha uma opcao: ", opt, sizeof(opt));
        switch (opt[0]) {
            case '1': cadastrar_industria(); break;
            case '2': registrar_producao(); break;
            case '3': gerar_relatorio_individual(); break;
            case '4': gerar_relatorio_global(); break;
            case '5': listar_industrias_brief(); press_enter_to_continue(); break;
            case '6': printf("Saindo...\n"); return;
            default: printf("Opcao invalida.\n"); press_enter_to_continue(); break;
        }
    }
}

// ---------- TELA DE LOGIN ----------
void tela_login() {
    create_default_admin_if_missing();
    int tentativas = 0;
    while (tentativas < 3) {
        printf("\n==== Login ====\n");
        char username[MAX_INPUT], password[MAX_INPUT];
        get_input("Usuario: ", username, sizeof(username));
        // leitura de senha sem echo simples:
        printf("Senha: ");
        if (fgets(password, sizeof(password), stdin) == NULL) password[0] = '\0';
        chomp(password);
        // possible: mask input with '*' (platform dependent). Using fgets to keep it simple.
        if (check_credentials(username, password)) {
            printf("\nLogin efetuado com sucesso. Bem-vindo, %s!\n", username);
            menu_principal();
            return;
        } else {
            tentativas++;
            printf("Credenciais inválidas. Tentativas: %d/3\n", tentativas);
        }
    }
    printf("Número máximo de tentativas excedido. Encerrando.\n");
}

// ---------- MAIN ----------
int main(int argc, char *argv[]) {
    (void)argc; (void)argv;
    // criar pasta relatorios se não existir (opcional)
    #ifdef _WIN32
        _mkdir(REPORTS_DIR);
    #else
        mkdir(REPORTS_DIR, 0755);
    #endif

    printf("Sistema PIM - Gerenciamento Ambiental (Terminal)\n");
    tela_login();
    printf("Programa finalizado.\n");
    return 0;
}
