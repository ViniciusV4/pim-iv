# Sistema de Gerenciamento Ambiental - PIM

Este projeto é um sistema desktop desenvolvido em **Linguagem C** para gerenciar cadastros, atualizações e relatórios de indústrias em uma startup de soluções ambientais. O sistema permite registrar informações de indústrias clientes, controlar a produção mensal de resíduos tratados, gerar relatórios individuais e globais, e garante a persistência de dados em arquivos CSV com criptografia simples para senhas de usuários.

---

## Funcionalidades principais

- **Autenticação de usuários:** Login seguro com senha criptografada (cifra de César simples).
- **Cadastro de indústrias:** Registro de dados completos de indústrias, incluindo responsável, CNPJ, endereço e contato.
- **Registro de produção mensal:** Controle de quantidade de resíduos tratados e custos estimados.
- **Geração de relatórios:**
  - Relatórios individuais por indústria (TXT ou CSV).
  - Relatórios globais agregando dados por cidade.
- **Persistência de dados:** Todos os dados são armazenados em arquivos CSV para consulta futura.
- **Segurança:** Senhas de usuários criptografadas e dados armazenados localmente.

---

## Estrutura de arquivos

- `main.c` - Arquivo principal do sistema.
- `users.csv` - Contém usuários cadastrados (senhas criptografadas).
- `industrias.csv` - Registro de indústrias.
- `producao.csv` - Registro de produção mensal.
- `relatorios/` - Pasta para exportação de relatórios em TXT ou CSV.

---

## Pré-requisitos

- **Compilador C** (ex: GCC)
- Sistema operacional compatível (Windows, Linux)
- Terminal ou prompt de comando para execução

---

## Instalação e execução

1. **Clonar o repositório:**
```bash
git clone https://github.com/ViniciusV4/pim-iv.git
cd pim-iv
```

2. Compile o programa:
```bash
gcc main.c -o pim_system
```
3. Execute o sistema:
```bash
./pim_system      # Linux/macOS
pim_system.exe    # Windows
```

4. Execute o sistema:
```bash
Usuário: admin
Senha: admin123
```

## Casos de uso principais

1. Login e autenticação
- Apenas usuários cadastrados podem acessar o sistema.
- Limite de 3 tentativas de login.

2. Cadastro de indústrias
- Inserção de dados detalhados: nome, CNPJ, contato, endereço e data de abertura.

3. Registro mensal de produção
-  Associa produção mensal a cada indústria.
- Registro de quantidade de resíduos tratados e custos estimados.

4. Geração de relatórios
- Individual: Resumo de produção por indústria, exportável em TXT ou CSV.
- Global: Soma total de resíduos e custos por cidade/região.

5. Listagem de indústrias
- Visualização rápida do ID e nome das empresas cadastradas.

## Segurança
- Senhas dos usuários são armazenadas de forma criptografada usando uma cifra de César simples.
- Arquivos CSV são usados para persistência de dados.
- Dados sensíveis podem ser integrados a criptografias mais avançadas em versões futuras.

## Observações
- O sistema funciona exclusivamente em terminal.
- A pasta relatorios/ é criada automaticamente caso não exista.
- O sistema suporta até 1000 indústrias na geração de relatórios globais.
- Desenvolvido com foco acadêmico para aprendizado de linguagem C, persistência em arquivos, fluxo de controle e estruturação de sistemas.

## 📚 Referências
- Tutorial de manipulação de arquivos em C: GeeksforGeeks - File Handling in C
- Cifra de César: Wikipedia - Caesar Cipher

## 🖥️ Tecnologias utilizadas
- Linguagem: C
- Compilador: GCC
- Persistência de dados: CSV
- Plataforma: Terminal/Console

## 👨‍💻 Autor
**Marcos Vinicius Moura Ferreira**

Projeto Integrado Multidisciplinar - UNIP
2025