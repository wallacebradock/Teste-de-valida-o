#include <stdio.h>
#include <string.h>
#include <assert.h>

// Definições dos códigos de retorno
#define VALIDO 1
#define INVALIDO 0

// Protótipos das funções de validação
int validar_email(const char *email);
int validar_idade(int idade);
int validar_senha(const char *senha);

// Implementações das funções de validação
int validar_email(const char *email) {
    if (email == NULL) return INVALIDO;
    
    int tem_arroba = 0;
    int tem_ponto = 0;
    int comprimento = strlen(email);
    
    if (comprimento < 5) return INVALIDO; // a@b.c
    
    for (int i = 0; i < comprimento; i++) {
        if (email[i] == '@') tem_arroba = 1;
        if (tem_arroba && email[i] == '.') tem_ponto = 1;
    }
    
    return (tem_arroba && tem_ponto) ? VALIDO : INVALIDO;
}

int validar_idade(int idade) {
    return (idade >= 0 && idade <= 120) ? VALIDO : INVALIDO;
}

int validar_senha(const char *senha) {
    if (senha == NULL) return INVALIDO;
    
    int comprimento = strlen(senha);
    return (comprimento >= 6 && comprimento <= 20) ? VALIDO : INVALIDO;
}

// Funções de teste
void test_validacao_email(void) {
    printf("Testando validação de email...\n");
    
    // Testa emails válidos
    assert(validar_email("usuario@exemplo.com") == VALIDO);
    assert(validar_email("nome.sobrenome@empresa.com.br") == VALIDO);
    
    // Testa emails inválidos
    assert(validar_email("usuario@") == INVALIDO);
    assert(validar_email("@exemplo.com") == INVALIDO);
    assert(validar_email("usuario.exemplo.com") == INVALIDO);
    assert(validar_email("") == INVALIDO);
    assert(validar_email(NULL) == INVALIDO);
    
    printf("✓ Todos os testes de email passaram!\n");
}

void test_validacao_idade(void) {
    printf("Testando validação de idade...\n");
    
    // Testa idades válidas
    assert(validar_idade(25) == VALIDO);
    assert(validar_idade(0) == VALIDO);
    assert(validar_idade(120) == VALIDO);
    
    // Testa idades inválidas
    assert(validar_idade(-5) == INVALIDO);
    assert(validar_idade(150) == INVALIDO);
    assert(validar_idade(-1) == INVALIDO);
    
    printf("✓ Todos os testes de idade passaram!\n");
}

void test_validacao_senha(void) {
    printf("Testando validação de senha...\n");
    
    // Testa senhas válidas
    assert(validar_senha("senha123") == VALIDO);
    assert(validar_senha("123456") == VALIDO);
    assert(validar_senha("abcdefghij") == VALIDO);
    
    // Testa senhas inválidas
    assert(validar_senha("12345") == INVALIDO);   // Muito curta
    assert(validar_senha("senhamuitolongademaistermuitolongamesmo") == INVALIDO); // Muito longa
    assert(validar_senha("") == INVALIDO);
    assert(validar_senha(NULL) == INVALIDO);
    
    printf("✓ Todos os testes de senha passaram!\n");
}

// Função principal
int main(void) {
    printf("INICIANDO TESTES DE VALIDAÇÃO\n\n");
    
    test_validacao_email();
    test_validacao_idade();
    test_validacao_senha();
    
    printf("\nTODOS OS TESTES PASSARAM!\n");
    return 0;
}