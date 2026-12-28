// Vincular o Trakt na propria TV com Authorization Code + PKCE.
//
// POR QUE ISTO EXISTE. MEDIDO na conta do dono: a RPC de credenciais do Nuvio
// (`sync_pull_provider_credentials`) devolve tmdb, mdblist, animeskip, introdb
// e os debrid — e NENHUM `trakt`. Como `art/trakt.txt` deixou de ir no pacote
// (era credencial de quem montou), quem instalasse ficaria sem Trakt, e e dele
// que sai o "Continuar assistindo". Esperar o app web escrever a linha na conta
// resolveria so para quem ja usa o app web.
//
// O verifier PKCE e aleatorio, fica local ao perfil e nunca sai do token
// exchange; nenhum client_secret e enviado por este aplicativo.
#ifndef NV_TRAKTAUTH_H
#define NV_TRAKTAUTH_H
#include <stddef.h>

typedef enum {
  TRA_PARADO = 0,
  TRA_PEDINDO,     // trocando o codigo de autorizacao
  TRA_AGUARDANDO,  // QR na tela, esperando autorizacao no navegador
  TRA_LIGADO,      // token obtido
  TRA_ERRO,
  TRA_INVALIDO     // token recusado (401) e refresh impossivel ou negado
} TraEstado;

// Comeca o fluxo num fio proprio. Idempotente enquanto um estiver em andamento.
void traktauth_comecar(void);

// Um passo. Chamar uma vez por quadro; nao bloqueia. A troca do codigo e
// executada em fio proprio.
void traktauth_passo(unsigned agoraMs);

TraEstado   traktauth_estado(void);
const char *traktauth_codigo(void);    // mantido para compatibilidade; sempre vazio
const char *traktauth_url(void);       // URL curta que abre o fluxo PKCE
int traktauth_autorizar(const char *codigo); // troca authorization code em fio proprio
int traktauth_restante_s(int *total);  // segundos ate o login vencer (-1 sem login); `total` = validade
const char *traktauth_erro(void);
int traktauth_aguardando(void);

void traktauth_cancelar(void);

// O VINCULO E POR PERFIL (trakt-p<N>.txt). O trakt.txt antigo, de antes dos
// perfis, e do perfil 1 e so dele: vira trakt-p1.txt na primeira leitura e
// nunca e copiado para outro perfil. Ver a nota no topo de traktauth.c.
//
// Carrega o token guardado para o perfil em vigor (1 ate alguem dizer outro) e
// o aplica em trakt.c. 1 quando havia token.
int  traktauth_carregar(void);
// O mesmo, escolhendo antes o perfil. Chamar no arranque, depois de
// dados_iniciar e de perfis_carregar_ativo, com perfis_ativo().
int  traktauth_carregar_perfil(int perfil);
// TROCA DE PERFIL: esquece a credencial em uso (trakt_esquecer — inclusive a
// que veio da conta pelo sync) e carrega a do perfil novo, ou nenhuma. 0 quando
// o perfil e o mesmo. Devolve 1 quando o Trakt estava ou ficou ligado, ou seja,
// quando as fileiras do Trakt na tela sao do perfil errado e a home tem de ser
// remontada. Um fio de troca ou de renovacao que ainda estiver no ar termina
// gravando no arquivo do perfil que o pediu, nunca no novo.
int  traktauth_trocar_perfil(int perfil);
int  traktauth_perfil(void);
// O token guardado NESTA TV para o perfil `p` (trakt-p<N>.txt), sem carregar
// nem trocar nada. 1 quando ha token e ele nao venceu no papel (o refresh e so
// do perfil ativo; vencido = 0 e o log diz). Trava de serie, modo Juntos.
int  traktauth_token_de(int p, char *tok, size_t tam);

// Esquece o vinculo de TODOS os perfis (chamado ao sair da conta).
void traktauth_esquecer(void);
// Disconnect only this profile; keep the local opt-out across account sync.
void traktauth_desconectar(void);
int traktauth_desconectado(void);

#endif
