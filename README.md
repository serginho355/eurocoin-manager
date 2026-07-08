# Gestor de Coleção de Moedas Euro

Trabalho prático desenvolvido em C para a unidade curricular de **Algoritmos e Estruturas de Dados I (AED1)**.

_Nota: Este repositório é uma cópia para fins de portfólio pessoal._

## Descrição

Aplicação de consola para gerir uma coleção pessoal de moedas euro. Permite registar países emissores, catalogar moedas regulares e comemorativas, acompanhar as moedas possuídas, identificar moedas em falta e partilhar repetidas com outros utilizadores.

## Autores

- Sérgio Paulo Vieira Carvalho [@serginho355](https://github.com/serginho355)
- Afonso Martim Carvalho Leite [@afonsooleite](https://github.com/afonsooleite)
- Pedro Manuel Mendes Neves [@pedro2516](https://github.com/pedro2516)

## Funcionalidades

| Opção | Descrição                                 |
| ----- | ----------------------------------------- |
| 1     | Definir países emissores                  |
| 2     | Consultar países emissores                |
| 3     | Definir moedas regulares emitidas         |
| 4     | Definir moedas comemorativas emitidas     |
| 5     | Registar moedas possuídas pelo utilizador |
| 6     | Listar moedas que o utilizador possui     |
| 7     | Listar moedas ausentes na coleção         |
| 8     | Exportar moedas repetidas                 |
| 9     | Importar ficheiro de outro utilizador     |
| 10    | Atualizar lista de moedas existentes      |

## Estruturas de Dados

```c
PAIS         — nome, acrónimo, ano de adesão ao euro
MOEDA        — valor facial, ano, quantidade, emissor, acrónimo
COMEMORATIVA — valor facial, ano, quantidade, emissor, metal, evento, acrónimo
```

## Ficheiros de Dados

| Ficheiro                  | Conteúdo                            |
| ------------------------- | ----------------------------------- |
| `paises.txt`              | Países emissores registados         |
| `moedasregulares.txt`     | Moedas regulares catalogadas        |
| `moedascomemorativas.txt` | Moedas comemorativas catalogadas    |
| `moedastodas.txt`         | Lista completa de moedas existentes |
| `moedaspossuidas.txt`     | Moedas possuídas pelo utilizador    |
| `moedasrepetidas.txt`     | Moedas repetidas para troca         |

## Compilação e Execução

### GCC (Linux/macOS/Windows com MinGW)

```bash
gcc main.c -o colecao
./colecao
```

### MSVC (Windows)

```cmd
cl main.c /Fe:colecao.exe
colecao.exe
```

## Requisitos

- Compilador C (GCC, Clang ou MSVC)
- Sistema operativo com suporte a ficheiros de texto
- Localização portuguesa configurada (`setlocale(LC_ALL, "Portuguese")`)
