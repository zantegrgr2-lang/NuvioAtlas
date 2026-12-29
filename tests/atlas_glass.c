#include "../src/ajustes.c"
#include <assert.h>
#include <math.h>

static void check_settings(void) {
  const int ops[] = { AJ_ATLAS_VIDRO_INTENSIDADE, AJ_ATLAS_VIDRO_OPACIDADE,
                      AJ_ATLAS_VIDRO_DESFOQUE, AJ_ATLAS_VIDRO_COR };
  for (int i = 0; i < 4; i++) {
    assert(valorPadrao[ops[i]] == 0);
    assert(somenteDesteAparelho(ops[i]));
    assert(ajOpcaoDisponivel(ops[i]));
    int found = 0;
    for (int j = 0; j < AJ_N_TELA; j++)
      if (TELA[j].tipo == IT_OPC && TELA[j].op == ops[i]) found++;
    assert(found == 1);
  }
  assert(ajustes_atlas_vidro_intensidade() == 1.0f);
  assert(ajustes_atlas_vidro_opacidade() == 1.0f);
  assert(ajustes_atlas_vidro_desfoque() == 1.0f);
  assert(ajustes_atlas_vidro_cor() == 0);
  valor[AJ_ATLAS_VIDRO_INTENSIDADE] = 2;
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 2;
  valor[AJ_ATLAS_VIDRO_DESFOQUE] = 2;
  valor[AJ_ATLAS_VIDRO_COR] = 1;
  assert(ajustes_atlas_vidro_intensidade() > 1.0f);
  assert(ajustes_atlas_vidro_opacidade() < 1.0f);
  assert(ajustes_atlas_vidro_desfoque() > 1.0f);
  assert(ajustes_atlas_vidro_cor() == 1);
  valor[AJ_VIDRO] = 1;
  for (int i = 0; i < 4; i++) assert(inativa(ops[i]));
  valor[AJ_VIDRO] = 2;
  assert(ajustes_vidro());
  for (int i = 0; i < 4; i++) assert(!inativa(ops[i]));
  assert(getenv("NUVIO_DADOS"));
  snprintf(dirAjustes, sizeof dirAjustes, "%s", getenv("NUVIO_DADOS"));
  assert(gravarArquivoVetor(valor));
  char caminho[600], linha[256];
  int encontrados = 0;
  snprintf(caminho, sizeof caminho, "%s/ajustes.txt", dirAjustes);
  FILE *f = fopen(caminho, "r");
  assert(f);
  while (fgets(linha, sizeof linha, f)) {
    if (!strcmp(linha, "atlasGlassIntensityLocal 2\n") ||
        !strcmp(linha, "atlasGlassTransparencyLocal 2\n") ||
        !strcmp(linha, "atlasGlassBlurLocal 2\n") ||
        !strcmp(linha, "atlasGlassColorLocal 1\n")) encontrados++;
  }
  fclose(f);
  assert(encontrados == 4);
  valor[AJ_ATLAS_VIDRO_INTENSIDADE] = 0;
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 0;
  valor[AJ_ATLAS_VIDRO_DESFOQUE] = 0;
  valor[AJ_ATLAS_VIDRO_COR] = 0;
  dados_iniciar(getenv("NUVIO_DADOS"));
  ajustes_dir(getenv("NUVIO_DADOS"));
  assert(valor[AJ_ATLAS_VIDRO_INTENSIDADE] == 2);
  assert(valor[AJ_ATLAS_VIDRO_OPACIDADE] == 2);
  assert(valor[AJ_ATLAS_VIDRO_DESFOQUE] == 2);
  assert(valor[AJ_ATLAS_VIDRO_COR] == 1);
}

static void pixel(unsigned char out[4]) {
  for (int i = 0; i < 4; i++) {
    gfx_novo_quadro();
    glClearColor(.4f, .4f, .4f, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    gfx_vidro_painel((GfxRect){100, 100, 400, 300}, .08f, .8f, 1);
  }
  glFinish();
  glReadPixels(300, 1080 - 250, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, out);
}

int main(void) {
  unsigned char neutral[4], blue[4], transparent[4], opaque[4], solid1[4], solid2[4];
  check_settings();
  assert(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) == 0);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
  SDL_Window *window = SDL_CreateWindow("atlas-glass", 0, 0, 1920, 1080, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
  assert(window && SDL_GL_CreateContext(window));
  gfx_tamanho_alvo(1920, 1080);
  assert(gfx_iniciar());
  setenv("NUVIO_SHOT_VIDRO_FOSCO", "0", 1);
  ajustes_teste_vidro_env();
  valor[AJ_ATLAS_VIDRO_COR] = 0; pixel(neutral);
  valor[AJ_ATLAS_VIDRO_COR] = 1; pixel(blue);
  assert((int)blue[2] - blue[0] > (int)neutral[2] - neutral[0] + 5);
  valor[AJ_ATLAS_VIDRO_COR] = 0;
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 1; pixel(opaque);
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 2; pixel(transparent);
  assert(transparent[0] > opaque[0] + 5);
  valor[AJ_VIDRO] = 1; valor[AJ_ATLAS_VIDRO_COR] = 0; pixel(solid1);
  valor[AJ_ATLAS_VIDRO_COR] = 2; pixel(solid2);
  assert(!memcmp(solid1, solid2, 4));
  SDL_Quit();
  puts("atlas glass: PASS");
  return 0;
}
