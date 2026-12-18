import json
import shutil
import socket
import subprocess
import sys
import tempfile
import time
import unittest

from pathlib import Path
from urllib.parse import urlencode
from urllib.request import Request, urlopen
from urllib.error import HTTPError

BASE = "http://127.0.0.1:8080"


def request(path, method="GET", params=None):
    body = None

    if method == "POST":
        body = urlencode(params or {}).encode()

    req = Request(BASE + path, data=body, method=method)

    with urlopen(req, timeout=5) as response:
        result = response.read().decode()

        if response.headers.get_content_type() == "application/json":
            return json.loads(result)

        return result


class UndoRedoTests(unittest.TestCase):

    def check_state(self, state, score, undo, redo):
        self.assertEqual(state["score1"], score)
        self.assertEqual(state["score2"], 0)
        self.assertEqual(state["canUndo"], undo)
        self.assertEqual(state["canRedo"], redo)

    def check_empty_history(self, endpoint):
        with self.assertRaises(HTTPError) as error:
            request(endpoint, "POST")

        self.assertEqual(error.exception.code, 409)
        error.exception.close()

    def test_all_sports(self):
        for sport in ["Basketball", "Football", "Badminton", "Cricket"]:
            with self.subTest(sport=sport):

                request("/start", "POST", {
                    "sport": sport,
                    "team1": "India",
                    "team2": "Japan",
                    "tossWin": "India",
                    "choice": "Bat"
                })

                # Empty history
                self.check_state(request("/scores"), 0, False, False)
                self.check_empty_history("/undo")
                self.check_empty_history("/redo")

                # Score
                state = request("/update", "POST", {
                    "team": "India",
                    "points": 1
                })
                self.check_state(state, 1, True, False)

                # Undo
                state = request("/undo", "POST")
                self.check_state(state, 0, False, True)

                # Redo
                state = request("/redo", "POST")
                self.check_state(state, 1, True, False)

                # New action after undo clears redo history
                request("/undo", "POST")
                state = request("/update", "POST", {
                    "team": "India",
                    "points": 1
                })
                self.check_state(state, 1, True, False)
                self.check_empty_history("/redo")


def main():
    executable = Path(sys.argv[1]).resolve()

    with socket.socket() as sock:
        sock.settimeout(0.5)
        if sock.connect_ex(("127.0.0.1", 8080)) == 0:
            raise RuntimeError("Stop the existing scoreboard server first.")

    # Isolate test data from real match archives
    with tempfile.TemporaryDirectory() as directory:
        folder = Path(directory)
        test_exe = folder / executable.name

        shutil.copy2(executable, test_exe)
        shutil.copytree(executable.parent / "public", folder / "public")

        server = subprocess.Popen([str(test_exe)], cwd=folder)

        try:
            deadline = time.monotonic() + 15

            while time.monotonic() < deadline:
                if server.poll() is not None:
                    raise RuntimeError("Server stopped unexpectedly.")

                try:
                    request("/scores")
                    break
                except OSError:
                    time.sleep(0.2)
            else:
                raise RuntimeError("Server failed to start.")

            suite = unittest.defaultTestLoader.loadTestsFromTestCase(
                UndoRedoTests
            )

            result = unittest.TextTestRunner(verbosity=2).run(suite)
            return 0 if result.wasSuccessful() else 1

        finally:
            server.terminate()
            try:
                server.wait(timeout=5)
            except subprocess.TimeoutExpired:
                server.kill()
                server.wait()


if __name__ == "__main__":
    sys.exit(main())