# Assinatura do repo mqii-cydia

Chave pública GPG: `mqii.asc` neste repo e página
https://mqii-dev.github.io/mqii-cydia/depictions/chave.html

Fingerprint: `5CC2 3025 3CC0 8C41 34C4 9CCF 326C 3C7D 9F29 5E16`
(mqii <mqii@muse.ai>, RSA 4096, só assinatura)

## Por que ainda não está assinando sozinho

O workflow `.github/workflows/pages.yml` regenera `Packages` e `Release`
a cada push e só copia `pool/`, `depictions/` e `index.html` pro site.
Arquivo assinado commitado na raiz não é servido, e a chave privada
nunca pode ir pro repo público. Pra assinar de verdade a cada publicação
faltam 2 coisas que só o dono do repo faz:

1. **Secret**: em Settings → Secrets and variables → Actions, criar
   `MQII_GPG_PRIVATE_KEY` com a chave privada (armored). Ela fica guardada
   fora do repo, na VM do Muse (`~/.mqii-private/gpg/`); pedir a entrega
   segura dela antes de colar. Nunca commitar a chave privada.
2. **Workflow**: colar o trecho abaixo em `.github/workflows/pages.yml`,
   substituindo o bloco que gera o `Release` (o `{ echo "Origin: mqii" ... } > Release`)
   dentro do passo "Montar site apt", e adicionar o `env:` no passo.

## Trecho pra colar

No passo `- name: Montar site apt`, adicionar logo abaixo de `run: |` não —
o `env` vai no nível do passo:

```yaml
      - name: Montar site apt
        env:
          MQII_GPG_PRIVATE_KEY: ${{ secrets.MQII_GPG_PRIVATE_KEY }}
        run: |
```

E trocar o bloco do `Release` por:

```bash
          python3 - <<'PY'
          import hashlib, datetime
          files = ["Packages", "Packages.gz", "Packages.bz2"]
          lines = ["Origin: mqii", "Label: mqii", "Suite: stable",
                   "Version: 1.0", "Codename: ios6",
                   "Architectures: iphoneos-arm", "Components: main",
                   "Description: Repositorio Cydia da mqii - iOS 6.1.6 / 8.4.1 / 9.3.5",
                   "Date: " + datetime.datetime.now(datetime.timezone.utc).strftime("%a, %d %b %Y %H:%M:%S UTC")]
          for algo, label in [("md5", "MD5Sum"), ("sha1", "SHA1"), ("sha256", "SHA256")]:
              lines.append(label + ":")
              for f in files:
                  data = open(f, "rb").read()
                  lines.append(" %s %d %s" % (hashlib.new(algo, data).hexdigest(), len(data), f))
          open("Release", "w").write("\n".join(lines) + "\n")
          PY
          cp ../mqii.asc .
          echo "$MQII_GPG_PRIVATE_KEY" | gpg --batch --import
          gpg --batch --yes --pinentry-mode loopback --digest-algo SHA256 --clearsign -o InRelease Release
          gpg --batch --yes --pinentry-mode loopback --digest-algo SHA256 -abs -o Release.gpg Release
```

Com isso, cada push gera `Release` com hashes, `InRelease` e
`Release.gpg` assinados, e serve a chave pública em `/mqii.asc`.
O Cydia clássico do iOS 6 continua funcionando (ele ignora a assinatura
se não tiver a chave); Sileo/Zebra passam a poder conferir o lacre.
