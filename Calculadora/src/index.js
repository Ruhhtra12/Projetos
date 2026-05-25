//Definindo depencias e etc
const readline = require('node:readline');

//Configurações iniciais
const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
});
//Definição de funções
function Soma(A,B){

}

//definições inicias de variáveis
let operacao = ''

//Código
console.log("Olá seja bem-vindo a calculadora\n-------------------------\nDigite o tipo de operação!\n[1]-Soma\n[2]-Subtração\n[3]-Multiplicação\n[4]-Divisão\n");

async()=>{let input = await rl.question('Digite a operação: ',input => {
    operacao = input;
    rl.close()
    console.clear()
} )

switch(input.operacao){
    case '1': Soma(Valor1,Valor2)
        break;
        case '2': subtracao(Valor1,Valor2)
            break;
        case '3': Multiplicacao(Valor1,Valor2)
        break;
        case '4': Divisao(Valor1,Valor2)
            break;
        default: console.error("Codigo incorreto!")
    }}  