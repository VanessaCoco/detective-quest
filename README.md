# 🕵️‍♀️ Detective Quest - Sistema de Investigação Criminal

## 📋 Informações do Projeto
**Faculdade:** Estácio de Sá  
**Disciplina:** Estrutura de Dados  
**Trabalho:** Desafio Detective Quest – Tema 4  
**Aluna:** Vanessa Coco  
**Matrícula:** 202302001301  
**E-mail:** santos.vanessacoco@outlook.com.br  
**Repositório GitHub:** VanessaCoco  

## 🎯 Objetivo
Desenvolver um sistema de investigação criminal em linguagem C que utilize estruturas de dados para gerenciar suspeitos e evidências de casos criminais.

## 📊 Estruturas de Dados Implementadas

### 1. Array Estático para Suspeitos
```c
typedef struct {
    int id;
    char nome[MAX_NOME];
    char telefone[20];
    char endereco[MAX_NOME];
    int idade;
    char historico[MAX_DESCRICAO];
    int suspeita;
} Suspeito;

Suspeito suspeitos[MAX_SUSPEITOS];