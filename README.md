# Simulador de campeonatos

Atividade da Unidade 2 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

O sistema organiza campeonatos de FPS, cadastrando times, registrando
partidas e mostrando a tabela e o campeão. A descrição completa está em
`DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema, escrita por você
├── ENUNCIADO.md    a atividade
├── PLANO.md        o plano feito com a IA (criado na etapa 3)
├── README.md       este arquivo
├── exemplos/       arquivos de entrada para testar
├── include/        um .hpp por classe
└── src/            um .cpp por classe, mais a interface
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```

Se o comando mudar, atualize esta seção. Na correção eu vou usar o que
estiver escrito aqui.

## Onde uso a STL

| Onde | O quê | Por quê |
| --- | --- | --- |
| `Campeonato` (`Campeonato.hpp:37`) | `map<string, Time>` | Guarda os times usando o nome como chave. A busca por nome fica direta e o `map` não deixa duas chaves iguais. |
| `Campeonato` (`Campeonato.hpp:38`) | `vector<Partida>` | Guarda as partidas na ordem em que foram registradas, que é a ordem que `mostrar-resultado` precisa. |
| `Campeonato` (`Campeonato.hpp:39`) | `set<string>` | Guarda uma chave por confronto, como `"A\|B"`. Como `set` não aceita repetição, fica fácil detectar confronto repetido. |
| `Campeonato::apagarTime` (`Campeonato.cpp:24`) | `map::find` | Encontra o time pelo nome sem percorrer todos os times. |
| `Campeonato::cadastrarTime` / `timeExiste` (`Campeonato.cpp:13,43`) | `map::count` | Verifica se o nome já existe antes de cadastrar. |
| `Campeonato::registrarResultado` (`Campeonato.cpp:72`) | `set::count` | Verifica se o confronto já foi registrado. |
| `Campeonato::classificacao` (`Campeonato.cpp:98`) | `vector<Time>` + `sort` | Copia os times para um vetor e ordena pela tabela. O `map` é ordenado por nome, não por vitórias/kills; o `vector` pode ser reordenado. O `sort` usa o `Time::operator<`, definido em `Time.cpp:26`. |
| `Campeonato::resultados` (`Campeonato.cpp:108`) | `vector<Partida>` | Devolve as partidas na ordem original para a interface mostrar. |
| `Interface` (`Interface.cpp:64,116,132`) | `vector<Time>` / `vector<Partida>` | Recebe os dados prontos das classes e só percorre para imprimir; a interface não guarda o estado do campeonato. |

## Como usei a IA

- Modelo usado: Big Pickle
- Um pedido que deu certo, e por que você acha que deu certo: O pedido das etapas aos poucos. Deu certo por que usei o prompt do pdf e também por que a descrição estava bem montada, logo veio um plano bem estruturado.
- Um pedido que deu errado, o que veio errado e como você mudou o pedido: um pedido de interface, toda vez que eu peço uma interface para o programa acho erros, logo deixei o programa apenas com comandos e com um comando <ajuda> para poder mostrar os comandos.
- Uma coisa que a IA sugeriu e você recusou, e por quê: Ela sugeriu um menu depois do código feito, recusei por quê  não vale a pena fazer isso depois de ter feito por comandos.

# Evolução
## Arquivo
- O que pedi à IA: criar uma classe `Persistencia` para salvar/carregar o campeonato em arquivo texto (`dados.txt`), automático, e ajustar o plano para salvar só ao sair (antes o plano previa salvar após cada comando).
- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio
diferente?): criou `Persistencia.hpp/.cpp` com `salvar` e `carregar` (retornam `bool`). O formato ficou por linha: `C;comecou;acabou;semVencedor;totalPartidas;campeao`, `T;nome;vitorias;kills`, `P;timeA;timeB;vencedor;killsA;killsB`. No `main` carrega no início (`Persistencia::carregar("dados.txt", campeonato)`) e salva uma vez ao sair (`Persistencia::salvar(...)`), sem opção nova no menu. O `set` de confrontos não é salvo: no carregar o `restaurar` recria ele a partir das partidas. Se `dados.txt` não existe, o `carregar` falha e o programa começa vazio (sem erro).
## Exceções
- O que pedi à IA: primeiro pedi um plano de onde trocar `bool`/erro ignorado por exceção e onde ficariam os `try/catch`, sem alterar código. Aprovei com ajustes: `restaurar` só se fosse simples; exceção no laço da interface continua lendo o próximo comando; texto no lugar de número não pode derrubar (confirmar como `lerInteiro` já trata); arquivo inexistente ao iniciar continua vazio; sem tipos novos de exceção; implementar em duas partes (1) `Campeonato`/`Persistencia` com `throw`, (2) `Interface`/`main` com `try/catch`.
- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê): no `Campeonato` os métodos de comando (`cadastrarTime`, `apagarTime`, `comecar`, `registrarResultado`, `registrarDesempate`) viraram `void` e lançam `std::invalid_argument` com a mensagem do erro; `encerrar` virou `void`. Em `Persistencia`, `salvar` virou `void` e lança `std::runtime_error` se não abrir/gravar; `carregar` continua `bool` (retorna `false` se `dados.txt` não existe = começa vazio) e lança `std::runtime_error` se o arquivo existe mas está malformado. Na `Interface` há um `try/catch(const std::exception& e)` dentro do `while(getline)`: mostra `erro: e.what()` e segue para o próximo comando. No `main` há `try/catch` separado em volta de carregar e de salvar, só avisando a falha. O `lerInteiro` já tratava texto não-numérico com `istringstream` (sem `stoi`), então não derruba. A compilação falhou entre as partes de propósito, porque `Interface/main` ainda chamavam a API antiga (`bool`). A IA também colocou `salvar` escrevendo em `.tmp` e depois `rename` (eu não pedi). No teste com `dados.txt` corrompido, o programa avisou `erro: arquivo de dados inválido` e não travou, mas ao sair o `salvar` sobrescreveu o arquivo com estado vazio e perdeu os dados originais — problema para revisar no Passo 3.
## Revisão
- O que a IA apontou, e os dois problemas que corrigi: a revisão apontou itens por prioridade. **Alta:** ao falhar o `carregar` (arquivo inválido), o `main` salvava estado vazio ao sair e apagava o `dados.txt`; `carregar`/`restaurar` não validavam consistência do arquivo (duplicados, time/vencedor inexistente, kills inválidas etc.); nome de time com `;` ou vazio podia quebrar o formato. **Média:** regras checadas em dois lugares (Interface e Campeonato), resultado aceitava vencedor com menos kills, e `encerrar-campeonato` apaga estado que a descrição diz manter no caso de 3 empatados. **Baixa:** mensagem de comando desconhecido fora da descrição e detalhes menores (`-0`). Corrigi dois: (1) não salvar por cima do `dados.txt` quando o carregar falha, com flag `podeSalvar` no `main.cpp` e aviso ao sair; (2) rejeitar nome de time vazio ou com `;` em `cadastrarTime` (`src/Campeonato.cpp`), lançando `invalid_argument`.
- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só acertou, uma coisa que ela errou): não corrigi a validação de consistência em `carregar`/`restaurar`, porque só acontece se o `dados.txt` for editado à mão e exigiria muitas verificações; deixei esse risco.
