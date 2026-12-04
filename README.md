# amplitUDE Workshops

Source of the website for the amplitUDE workshops (ZIM, University of Duisburg-Essen). Each workshop is a folder under `docs/`.
Built with [MkDocs Material](https://squidfunk.github.io/mkdocs-material/) and published with GitHub Pages.

## Publish on GitHub Pages

1. Create an empty repository on GitHub and push this folder to the `main` branch.
2. In the repository, open **Settings › Pages** and set **Source** to **GitHub Actions**.
3. Every push to `main` now builds and deploys the site (see `.github/workflows/deploy.yml`).
   The address is shown in **Settings › Pages**, usually `https://<user-or-org>.github.io/<repo>/`.
4. Set `site_url` and `repo_url` in `mkdocs.yml` to the real addresses.

## Edit locally

```bash
pip install -r requirements.txt
mkdocs serve        # preview at http://127.0.0.1:8000
mkdocs build --strict
```

## Structure

| Path | Content |
|---|---|
| `docs/index.md` | Landing page listing all workshops |
| `docs/onboarding/` | Getting Started on amplitUDE: exercises, reference, next steps, downloads |

To add a workshop, create `docs/<name>/` and add a section to `nav` in `mkdocs.yml`.

## Before each run of the course

- [ ] Partition name and account in all job scripts (`ONBOARDING` in December 2026)
- [ ] Module names for the compiler and MPI (`module avail`); `gcc` and `openmpi` are placeholders
- [ ] Reservation name, if jobs need `#SBATCH --reservation=...`
- [ ] Core counts in Hands-on 4 fit the partition: participants × 2 × (1 + 2 + 4 + 8) cores
- [ ] Date, time and room on the home page
- [ ] Facts against the official documentation: quotas, workspace limits, login procedure
