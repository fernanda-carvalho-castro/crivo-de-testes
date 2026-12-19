# Guia de commits

Este repositório segue o padrão **Conventional Commits** para as mensagens de commit. Um commit bem escrito economiza tempo, evita confusão e mostra maturidade como desenvolvedora.

## Estrutura

```
tipo(escopo): descrição curta

corpo opcional explicando o porquê da mudança
```

- **tipo** — o que a mudança faz (tabela abaixo).
- **escopo** — opcional; a parte do projeto afetada, ex.: `crivo`, `gerador`, `testes`, `readme`.
- **descrição** — curta, no imperativo e sem ponto final, ex.: `adiciona`, `corrige`, `remove`.

## Tipos

| Tipo | Quando usar |
|---|---|
| `feat` | Nova funcionalidade ou recurso |
| `fix` | Correção de erro ou bug |
| `refactor` | Melhoria do código sem mudar o comportamento |
| `docs` | Mudanças só na documentação (README, comentários) |
| `style` | Formatação e estilo, sem mudar a lógica |
| `perf` | Melhoria de desempenho |
| `test` | Adição ou alteração de testes |
| `chore` | Manutenção e configuração (dependências, arquivos do projeto) |
| `build` | Sistema de build (CMake, compilação) |
| `ci` | Integração contínua (GitHub Actions) |
| `revert` | Desfazer um commit anterior |

## Exemplos deste projeto

```
feat(crivo): adiciona contagem de resultados INDEFINIDO
fix(gerador): corrige código de saída em erro de configuração
test: adiciona teste de temperatura negativa
docs(readme): explica como compilar e rodar os testes
build: registra os testes no CTest
refactor: extrai a leitura de configuração para função própria
```

## Dicas rápidas

- Um commit por mudança: se a descrição precisa de "e", provavelmente são dois commits.
- Primeira linha com no máximo ~72 caracteres; o resto vai no corpo.
- Explique o **porquê**, não só o **o quê** — o código já mostra o quê.
- Mudança que quebra compatibilidade: adicione `!` após o tipo, ex.: `feat!: muda o formato do arquivo de configuração`.
