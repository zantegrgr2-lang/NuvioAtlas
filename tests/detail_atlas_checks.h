static void atlas_settings(int fundo) {
  char path[1024];
  snprintf(path, sizeof path, "%s/ajustes.txt", dados_dir());
  FILE *f = fopen(path, "a");
  assert(f);
  assert(fprintf(f, "paginaEstiloVersaoLocal 1\npaginaEstilo2Local 2\n"
                    "paginaFundoLocal %d\npaginaFundoCorLocal 12\n", fundo) > 0);
  assert(!fclose(f));
  ajustes_dir(dados_dir());
  assert(ajustes_pagina_estilo() == PAGINA_ESTILO_ATLAS);
  assert(ajustes_pagina_fundo() == fundo);
}

static void atlas_pixel(int x, int y, unsigned char rgba[4]) {
  glFinish();
  glReadPixels(x, 1079 - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
}

static void atlas_frame(void) {
  gfx_novo_quadro();
  glClearColor(0, 0, 0, 1);
  glClear(GL_COLOR_BUFFER_BIT);
  detalheFundo(1);
}

static int atlas_checks(void) {
  unsigned char fora[4], dentro[4], pagina[4], car[4], video[4], imagens[2][9][4];
  float raio, opac;
  GfxRect janela, alvo;
  char path[1024], buf[8192];
  FILE *src, *dst;
  size_t n;

  atlas_settings(1);
  abrir(1, 0, 0, 0);
  assert(atlasPaginaAtiva() && paginaEstilo() == PAGINA_ESTILO_ATLAS);
  assert(secaoN(SEC_ABAS_INFO) == 0 && secaoN(SEC_NOTAS) == 0);
  janela = atlasJanela();
  assert(janela.x > 0 && janela.y > 0 &&
         janela.x + janela.w < NV_TELA_W && janela.y + janela.h < NV_TELA_H);
  t = 1; pg = 0; carro = 0; saindo = 0;
  backdropRect(&alvo, &opac);
  assert(fabsf(alvo.x - janela.x) < .1f && fabsf(alvo.w - janela.w) < .1f);
  assert(detail_cobre_tela());
  atlas_frame();
  atlas_pixel(10, 10, fora);
  atlas_pixel(800, 400, dentro);
  assert(abs((int)dentro[0] - fora[0]) + abs((int)dentro[1] - fora[1]) +
         abs((int)dentro[2] - fora[2]) > 25);
  memcpy(pagina, dentro, sizeof pagina);

  carro = 1; carN = 1; carPos = carAplicado = 0; carOff = 0;
  carIdx[0] = idx; carCheia = 1; cartao = .005f;
  alvo = carBuraco(&raio);
  assert(fabsf(alvo.x - janela.x) < 1 && fabsf(alvo.w - janela.w) < 1);
  assert(raio > 20);
  assert(carDesenhaFundo());
  atlas_frame();
  atlas_pixel(800, 400, car);
  for (int i = 0; i < 3; i++) assert(abs((int)car[i] - pagina[i]) < 8);

  atlasTrailerTeste = 1; trailerFade = 1;
  atlas_frame();
  atlas_pixel(800, 400, video);
  atlas_pixel(10, 10, fora);
  assert(video[3] < 16 && fora[3] > 240);
  carro = 0;
  atlas_frame();
  atlas_pixel(800, 400, video);
  atlas_pixel(10, 10, fora);
  assert(video[3] < 16 && fora[3] > 240);
  atlasTrailerTeste = 0; trailerFade = 0;

  snprintf(path, sizeof path, "%s/home-backdrop.jpg", dados_dir());
  src = fopen("deploy/app/art/00.jpg", "rb");
  dst = fopen(path, "wb");
  assert(src && dst);
  while ((n = fread(buf, 1, sizeof buf, src)) != 0) assert(fwrite(buf, 1, n, dst) == n);
  assert(!ferror(src) && !fclose(src) && !fclose(dst));
  for (int modo = 0; modo <= 2; modo += 2) {
    atlas_settings(modo);
    const char *arte = modo == 2 ? ajustes_home_backdrop() : arteDe(idx);
    assert(arte);
    for (int i = 0; i < 300 && !tex_obter_hero(arte); i++) {
      tex_bombear(3);
      SDL_Delay(10);
    }
    assert(tex_obter_hero(arte));
    for (int i = 0; i < 50; i++) { atlas_frame(); SDL_Delay(10); }
    atlas_pixel(10, 10, fora);
    int maior = 0;
    for (int i = 0; i < 9; i++) {
      int dif = 0;
      atlas_pixel(400 + (i % 3) * 500, 220 + (i / 3) * 290, imagens[modo / 2][i]);
      for (int c = 0; c < 3; c++) dif += abs((int)imagens[modo / 2][i][c] - fora[c]);
      if (dif > maior) maior = dif;
    }
    assert(maior > 20);
    atlasTrailerTeste = 1; trailerFade = 1;
    atlas_frame();
    atlas_pixel(800, 400, video);
    assert(video[3] < 16);
    atlasTrailerTeste = 0; trailerFade = 0;
  }
  int diferenca = 0;
  for (int i = 0; i < 9; i++)
    for (int c = 0; c < 3; c++)
      diferenca += abs((int)imagens[0][i][c] - imagens[1][i][c]);
  assert(diferenca > 50);
  puts("detail atlas: PASS");
  return 0;
}
