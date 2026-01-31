=========================================================
EP - Indexador e Buscador de Palavras
=========================================================

1. COMPILAÇÃO
Para compilar o programa, utilize um compilador C padrão (como gcc). Abra o terminal na pasta onde o arquivo 'ep.c' está salvo e execute:

    gcc ep.c -o ep

Isso irá gerar um executável chamado 'ep' (ou 'ep.exe' no Windows).

2. EXECUÇÃO
O programa deve ser executado via linha de comando, passando dois argumentos obrigatórios:
    Argumento 1: Nome do arquivo de texto a ser lido.
    Argumento 2: Tipo de estrutura de dados para o índice ('lista' ou 'arvore').

Exemplos de uso:
    
    ./ep texto.txt lista
    ./ep texto.txt arvore

3. UTILIZAÇÃO
Após o carregamento do arquivo e a exibição das estatísticas iniciais, o prompt "> " será exibido.
Os comandos disponíveis são:

    busca <palavra>
        Realiza a busca da palavra especificada e exibe as linhas onde ela ocorre.
        Exemplo: > busca algorithm

    fim
        Encerra a execução do programa.

4. OBSERVAÇÕES
- O programa ignora diferenças entre maiúsculas e minúsculas.
- Pontuações são ignoradas e hifens separam palavras.
