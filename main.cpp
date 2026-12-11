#include <iostream>
#include <string>
#include <map>
#include <iomanip>

using namespace std;

/*
 * ============================================================================
 * SIMULAÇÃO DIDÁTICA: COMO FUNCIONA O "AI CONTROL" NA PRÁTICA
 * ============================================================================
 * Este código em C++ demonstra, de forma simplificada e em uma única classe,
 * os 3 pilares que costumam existir por trás de uma lava e seca moderna:
 *
 *   1) SENSORES (peso, água, temperatura e esforço do motor inverter)
 *   2) ALGORITMOS DE AJUSTE (tempo, água e velocidade do ciclo)
 *   3) APRENDIZADO DE HÁBITOS (estatística simples do que você mais usa)
 *
 * Observação: não é uma IA conversacional como o ChatGPT; é engenharia de
 * firmware (provavelmente em C ou C++) próxima ao hardware.
 * ============================================================================
 */

class MaquinaLavarAIControl {
private:
    // ------------------------------------------------------------------------
    // PILAR 1: DADOS LIDOS DOS SENSORES (simulados)
    // ------------------------------------------------------------------------
    double pesoEstimadoKg = 0.0;        // Peso aproximado da roupa no tambor
    double nivelAguaLitros = 0.0;       // Quantidade de água calculada/medida
    int temperaturaAguaC = 30;          // Temperatura atual/desejada em °C
    double correnteMotorAmperes = 0.0;  // Esforço do motor inverter (em Ampères)

    // ------------------------------------------------------------------------
    // PILAR 2: PARÂMETROS DEFINIDOS PELO ALGORITMO DE AJUSTE
    // ------------------------------------------------------------------------
    int tempoLavagemMin = 0;            // Tempo total do ciclo em minutos
    int velocidadeCentrifugacaoRPM = 0; // Velocidade do tambor (RPM)

    // ------------------------------------------------------------------------
    // PILAR 3: MEMÓRIA DE HÁBITOS (ESTATÍSTICA SIMPLES)
    // Guarda quantas vezes o usuário escolheu cada combinação de
    // "Ciclo + Temperatura". Não precisa de rede neural para isso!
    // ------------------------------------------------------------------------
    map<string, int> historicoDeUso;

public:
    // ========================================================================
    // PASSO 1: LEITURA DOS SENSORES + MOTOR INVERTER
    // ========================================================================
    // Na prática, quando você aperta "Iniciar", o tambor gira devagar algumas
    // vezes. O motor inverter mede quanta força (corrente elétrica) precisou
    // fazer para girar o tambor e, com isso, estima o peso da roupa.
    void lerSensores(double correnteMotor, int temperaturaEscolhida) {
        correnteMotorAmperes = correnteMotor;
        temperaturaAguaC = temperaturaEscolhida;

        // Fórmula simplificada: quanto maior o esforço do motor, mais roupa há.
        // Ex.: 1.0 A ≈ 2.5 kg de roupa.
        pesoEstimadoKg = correnteMotorAmperes * 2.5;

        cout << "\n[1. SENSORES] Lendo dados do hardware...\n";
        cout << "  - Esforco do motor inverter: " << fixed << setprecision(1)
             << correnteMotorAmperes << " A\n";
        cout << "  - Peso estimado da roupa:    " << pesoEstimadoKg << " kg\n";
        cout << "  - Temperatura selecionada:   " << temperaturaAguaC << " C\n";
    }

    // ========================================================================
    // PASSO 2: ALGORITMOS DE AJUSTE AUTOMÁTICO
    // ========================================================================
    // Com os dados dos sensores em mãos, o programa usa regras e cálculos
    // para decidir o melhor tempo de lavagem, volume de água e rotação.
    void ajustarCiclo(const string& tipoCiclo) {
        cout << "\n[2. ALGORITMO DE AJUSTE] Calculando parametros ideais...\n";

        // Regra de água: aproximadamente 8 litros por kg de roupa
        nivelAguaLitros = pesoEstimadoKg * 8.0;

        // Regra de tempo e velocidade conforme peso e tipo de ciclo
        if (tipoCiclo == "Rapido") {
            tempoLavagemMin = 15 + static_cast<int>(pesoEstimadoKg * 2);
            velocidadeCentrifugacaoRPM = 800;
        } else if (tipoCiclo == "Delicado") {
            tempoLavagemMin = 35 + static_cast<int>(pesoEstimadoKg * 3);
            velocidadeCentrifugacaoRPM = 600; // Menos RPM para proteger o tecido
        } else {
            // Ciclo padrão (ex.: Algodão / Dia a Dia)
            tempoLavagemMin = 45 + static_cast<int>(pesoEstimadoKg * 5);
            velocidadeCentrifugacaoRPM = (pesoEstimadoKg > 6.0) ? 1200 : 1000;
        }

        cout << "  - Ciclo escolhido:           " << tipoCiclo << "\n";
        cout << "  - Agua necessaria:           " << nivelAguaLitros << " litros\n";
        cout << "  - Tempo de lavagem:          " << tempoLavagemMin << " minutos\n";
        cout << "  - Velocidade do tambor:      " << velocidadeCentrifugacaoRPM << " RPM\n";
    }

    // ========================================================================
    // PASSO 3: APRENDIZADO DE HÁBITOS (ESTATÍSTICA E REGRAS ADAPTATIVAS)
    // ========================================================================
    // Toda vez que você lava roupa, a máquina salva o padrão usado.
    void registrarHabito(const string& tipoCiclo, int temperatura) {
        string chave = tipoCiclo + " (" + to_string(temperatura) + " C)";
        historicoDeUso[chave]++;

        cout << "\n[3. APRENDIZADO DE HABITOS] Padrao salvo na memoria: "
             << chave << " (usado " << historicoDeUso[chave] << "x)\n";
    }

    // Quando você liga a máquina no dia seguinte, ela olha o histórico
    // e sugere automaticamente a opção que você mais repete.
    void sugerirProximoCiclo() const {
        cout << "\n[SUGESTAO NO PAINEL] Analisando seu historico...\n";

        if (historicoDeUso.empty()) {
            cout << "  - Ainda sem historico. Sugestao padrao: Algodao (30 C)\n";
            return;
        }

        string cicloMaisUsado;
        int maiorFrequencia = 0;

        for (const auto& item : historicoDeUso) {
            if (item.second > maiorFrequencia) {
                maiorFrequencia = item.second;
                cicloMaisUsado = item.first;
            }
        }

        cout << "  -> Sugestao inteligente: " << cicloMaisUsado
             << " (voce usou " << maiorFrequencia << " vezes)\n";
    }

    // Método completo que executa uma lavagem do começo ao fim
    void iniciarLavagem(const string& tipoCiclo, double correnteMotor, int temperatura) {
        cout << "\n============================================================\n";
        cout << "INICIANDO LAVAGEM: " << tipoCiclo << "\n";
        cout << "============================================================";

        lerSensores(correnteMotor, temperatura);
        ajustarCiclo(tipoCiclo);
        registrarHabito(tipoCiclo, temperatura);
    }
};

int main() {
    MaquinaLavarAIControl lavaESeca;

    // Simulação 1: Pouca roupa (motor faz menos esforço: 1.2 A)
    lavaESeca.iniciarLavagem("Dia a Dia", 1.2, 30);

    // Simulação 2: Muita roupa (motor faz mais esforço: 3.2 A)
    lavaESeca.iniciarLavagem("Dia a Dia", 3.2, 30);

    // Simulação 3: Roupa delicada (esforço médio: 1.8 A)
    lavaESeca.iniciarLavagem("Delicado", 1.8, 20);

    // No próximo uso, o painel já sugere o hábito mais frequente do usuário
    lavaESeca.sugerirProximoCiclo();

    return 0;
}
