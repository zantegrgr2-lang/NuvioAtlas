#include "../src/ajustes.c"
#include <assert.h>
#include <math.h>

static void check_settings(void) {
  const int ops[] = { AJ_ATLAS_VIDRO_INTENSIDADE, AJ_ATLAS_VIDRO_OPACIDADE,
                      AJ_ATLAS_VIDRO_DESFOQUE, AJ_ATLAS_VIDRO_COR };
  for (int i = 0; i < 4; i++) {
    assert(valorPadrao[ops[i]] == (i == 3 ? 0 : 50));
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
  for (int i = 0; i < 3; i++) {
    assert(OPCOES[ops[i]].tipo == OP_NUMERO);
    assert(OPCOES[ops[i]].min == 0 && OPCOES[ops[i]].max == 100);
    assert(OPCOES[ops[i]].passo == 5 && !strcmp(OPCOES[ops[i]].sufixo, "%"));
  }
  valor[AJ_ATLAS_VIDRO_INTENSIDADE] = 100;
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 100;
  valor[AJ_ATLAS_VIDRO_DESFOQUE] = 100;
  valor[AJ_ATLAS_VIDRO_COR] = 9;
  assert(ajustes_atlas_vidro_intensidade() == 2.0f);
  assert(fabsf(ajustes_atlas_vidro_opacidade() - 0.6f) < 0.001f);
  assert(ajustes_atlas_vidro_desfoque() == 2.0f);
  assert(ajustes_atlas_vidro_cor() == 9);
  valor[AJ_ATLAS_VIDRO_INTENSIDADE] = 0;
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 0;
  valor[AJ_ATLAS_VIDRO_DESFOQUE] = 0;
  assert(ajustes_atlas_vidro_intensidade() == 0.0f);
  assert(ajustes_atlas_vidro_opacidade() == 1.4f);
  assert(ajustes_atlas_vidro_desfoque() == 0.0f);
  valor[AJ_ATLAS_VIDRO_INTENSIDADE] = 100;
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 75;
  valor[AJ_ATLAS_VIDRO_DESFOQUE] = 60;
  valor[AJ_ATLAS_VIDRO_COR] = 5;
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
    if (!strcmp(linha, "atlasGlassIntensityLocal 100\n") ||
        !strcmp(linha, "atlasGlassTransparencyLocal 75\n") ||
        !strcmp(linha, "atlasGlassBlurLocal 60\n") ||
        !strcmp(linha, "atlasGlassColorLocal 5\n")) encontrados++;
  }
  fclose(f);
  assert(encontrados == 4);
  valor[AJ_ATLAS_VIDRO_INTENSIDADE] = 0;
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 0;
  valor[AJ_ATLAS_VIDRO_DESFOQUE] = 0;
  valor[AJ_ATLAS_VIDRO_COR] = 0;
  dados_iniciar(getenv("NUVIO_DADOS"));
  ajustes_dir(getenv("NUVIO_DADOS"));
  assert(valor[AJ_ATLAS_VIDRO_INTENSIDADE] == 100);
  assert(valor[AJ_ATLAS_VIDRO_OPACIDADE] == 75);
  assert(valor[AJ_ATLAS_VIDRO_DESFOQUE] == 60);
  assert(valor[AJ_ATLAS_VIDRO_COR] == 5);

  f = fopen(caminho, "w");
  assert(f);
  fputs("atlasGlassIntensityLocal 1\n"
        "atlasGlassTransparencyLocal 2\n"
        "atlasGlassBlurLocal 1\n"
        "atlasGlassColorLocal 3\n", f);
  assert(fclose(f) == 0);
  ajustes_dir(getenv("NUVIO_DADOS"));
  assert(valor[AJ_ATLAS_VIDRO_INTENSIDADE] == 30);
  assert(valor[AJ_ATLAS_VIDRO_OPACIDADE] == 75);
  assert(valor[AJ_ATLAS_VIDRO_DESFOQUE] == 35);
  assert(valor[AJ_ATLAS_VIDRO_COR] == 3);
  f = fopen(caminho, "r");
  assert(f);
  int viuVersao = 0;
  while (fgets(linha, sizeof linha, f))
    if (!strcmp(linha, "atlasGlassPercentVersionLocal 1\n")) viuVersao = 1;
  fclose(f);
  assert(viuVersao);
}

static void check_previews(void) {
  PvEst first, second;
  pgPrevia(&first, AJ_PAGINA_ESTILO, 2, 300);
  assert(first.tipo == PV_ATLAS_PAGINA);
  pgPrevia(&first, AJ_PAGINA_FUNDO, 0, 300);
  pgPrevia(&second, AJ_PAGINA_FUNDO, 1, 300);
  assert(first.tipo == PV_ATLAS_PAGINA && second.atlasFundo == 1);
  assert(pvChaveDe(&first) != pvChaveDe(&second));
  pgPrevia(&first, AJ_PAGINA_FUNDO_COR, 0, 300);
  pgPrevia(&second, AJ_PAGINA_FUNDO_COR, 1, 300);
  assert(first.atlasFundo == 1 && second.atlasCor == 1);
  assert(pvChaveDe(&first) != pvChaveDe(&second));
  const int ops[] = { AJ_ATLAS_VIDRO_INTENSIDADE, AJ_ATLAS_VIDRO_OPACIDADE,
                      AJ_ATLAS_VIDRO_DESFOQUE, AJ_ATLAS_VIDRO_COR };
  for (int i = 0; i < 4; i++) {
    pgPrevia(&first, ops[i], 0, 300);
    pgPrevia(&second, ops[i], i == 3 ? 9 : 100, 300);
    assert(first.tipo == PV_ATLAS_VIDRO && second.tipo == PV_ATLAS_VIDRO);
    assert(pvChaveDe(&first) != pvChaveDe(&second));
  }
  valor[AJ_PAGINA_ESTILO] = 0;
  assert(!inativa(AJ_HOME_BACKDROP));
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
  unsigned char neutral[4], blue[4], red[4], transparent[4], opaque[4], solid1[4], solid2[4];
  check_settings();
  check_previews();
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
  valor[AJ_ATLAS_VIDRO_COR] = 5; pixel(red);
  assert((int)red[0] - red[2] > (int)neutral[0] - neutral[2] + 5);
  valor[AJ_ATLAS_VIDRO_COR] = 0;
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 25; pixel(opaque);
  valor[AJ_ATLAS_VIDRO_OPACIDADE] = 75; pixel(transparent);
  assert(transparent[0] > opaque[0] + 5);
  valor[AJ_VIDRO] = 1; valor[AJ_ATLAS_VIDRO_COR] = 0; pixel(solid1);
  valor[AJ_ATLAS_VIDRO_COR] = 2; pixel(solid2);
  assert(!memcmp(solid1, solid2, 4));
  SDL_Quit();
  puts("atlas glass: PASS");
  return 0;
}
