# Publishing srcml_caller

Update the version in setup.py and CMakeLists.txt together. Push the commit and publish a GitHub release with the matching tag, for example `v0.6.0`.

The Wheels workflow tests the wheels and checks the source distribution. Review the run and approve the `pypi` deployment on GitHub. PyPI trusts the GitHub publisher for owner `pthom`, repository `srcml_caller`, workflow `wheels.yml`, environment `pypi`. No stored PyPI token is needed.

To rebuild an existing tag before any files have been published, run Wheels from `main` and enter the tag in `release_tag`. Leave it blank for a test build. Check the selected tag before approving the deployment.
