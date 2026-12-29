#include <assert.h>
#include "dados.h"
#include <SDL2/SDL_image.h>
#include "gl_compat.h"
#define pessoa_pedir capture_person
#define extras_n_colecao fixture_collection_count
#define desc_buscar_pessoa fixture_find_person
#include "../src/detail.c"
#undef pessoa_pedir
#undef extras_n_colecao
#undef desc_buscar_pessoa

static int requests;
static long requested_id;
int fixture_collection_count(void) { return 2; }
long fixture_find_person(const char *name, long title, const char *type) {
  (void)name;
  (void)title;
  (void)type;
  return 5151;
}
void capture_person(long id, const char *name, const char *photo) {
  (void)name;
  (void)photo;
  requests++;
  requested_id = id;
}

int main(void) {
  const char *dir = getenv("NUVIO_DADOS");
  char settings[700];
  assert(dir);
  dados_iniciar("deploy/app/art");
  snprintf(settings, sizeof settings, "%s/ajustes.txt", dir);
  assert(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) == 0);
  IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
  SDL_Window *window = SDL_CreateWindow("TV cast", 0, 0, 1920, 1080,
                                        SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
  assert(window);
  SDL_GLContext gl = SDL_GL_CreateContext(window);
  assert(gl);
  gfx_tamanho_alvo(1920, 1080);
  assert(gfx_iniciar());
  assert(txt_iniciar("deploy/app", 1));
  tex_iniciar(32);
  SDL_Delay(2);

  for (int style = 0; style < 2; style++) {
    FILE *f = fopen(settings, "w");
    assert(f);
    fprintf(f, "paginaEstilo2Local %d\n", style);
    fclose(f);
    ajustes_dir(dir);
    for (int series = 0; series < 2; series++) {
      CatItem title = {0};
      snprintf(title.tipo, sizeof title.tipo, "%s", series ? "series" : "movie");
      snprintf(title.titulo, sizeof title.titulo, "Cast fixture");
      snprintf(title.imdb, sizeof title.imdb, "tt1234567");
      title.nElenco = 1;
      snprintf(title.elenco[0].nome, sizeof title.elenco[0].nome, "Actor");
      for (int keypad = 0; keypad < 2; keypad++) for (int missing_id = 0; missing_id < 2; missing_id++) {
        title.elenco[0].tmdb = missing_id ? 0 : 5150;
        cat_definir_tudo(&title, 1, NULL, 0);
        idx = 0;
        carro = 0; aberto = 1; saindo = 0; nivel = 1;
        foco.fileira = SEC_ELENCO; foco.coluna = 0;
        pessoaAberta = colListaAberta = 0;
        rolagemDoHero = 0;
        abaInfo = 1;
        assert(heroSpecAtivo());
        assert(paginaEstilo() == (style ? PAGINA_ESTILO_ORBITA : PAGINA_ESTILO_VITRINE));
        assert(abaIdDe(abaInfo) == ABA_COLECAO);
        if (!style) {
          snprintf(cbIdTitulo, sizeof cbIdTitulo, "%s", title.imdb);
          cbAt = 0;
          cbMontar();
          cbAt = cbPosSecao(CB_ELENCO);
          cbElFoco = cbRelZona = 0;
          assert(cbAt > 0);
        }
        SDL_Event event = {0};
        event.key.keysym.sym = keypad ? SDLK_KP_ENTER : SDLK_RETURN;
        okDesceEm = requests = 0;
        requested_id = 0;
        event.type = SDL_KEYDOWN; detail_evento(&event);
        event.type = SDL_KEYUP; detail_evento(&event);
        if (missing_id) {
          assert(pessoaBusca);
          for (int wait = 0; wait < 1000 && pessoaBusca; wait++) {
            pessoaBuscaAtualizar();
            if (pessoaBusca) SDL_Delay(1);
          }
        }
        assert(requests == 1 && requested_id == (missing_id ? 5151 : 5150) && pessoaAberta);
        assert(!colListaAberta);
      }
    }
  }
  carro = 1; carCheia = 0; aberto = 1; saindo = 0; nivel = 1;
  foco.fileira = SEC_ELENCO; foco.coluna = 0;
  pessoaAberta = colListaAberta = 0;
  abaInfo = 1; requests = 0; okDesceEm = 0;
  assert(!heroSpecAtivo() && abaIdDe(abaInfo) == ABA_COLECAO);
  SDL_Event event = {0};
  event.key.keysym.sym = SDLK_RETURN;
  event.type = SDL_KEYDOWN; detail_evento(&event);
  event.type = SDL_KEYUP; detail_evento(&event);
  assert(!requests && !pessoaAberta && colListaAberta);
  tex_encerrar();
  txt_encerrar();
  SDL_GL_DeleteContext(gl);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
